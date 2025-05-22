// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBushCluster.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Interface/WTPlayerStateInterface.h"
#include "GameFramework/PlayerState.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Components/CapsuleComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "Character/WTCharacterBase.h"
#include "UObject/ConstructorHelpers.h"


AWTBushCluster::AWTBushCluster()
{
	PrimaryActorTick.bCanEverTick = true;
    ClusterVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("ClusterVolume"));
    RootComponent = ClusterVolume;
    ClusterVolume->SetCollisionObjectType(ECC_WorldDynamic);
    ClusterVolume->SetCollisionResponseToAllChannels(ECR_Overlap);
    ClusterVolume->SetGenerateOverlapEvents(true);
    ClusterVolume->OnComponentBeginOverlap.AddDynamic(this, &AWTBushCluster::OnClusterBeginOverlap);
    ClusterVolume->OnComponentEndOverlap.AddDynamic(this, &AWTBushCluster::OnClusterEndOverlap);

    BushInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("BushInstances"));
    BushInstances->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Script/Engine.StaticMesh'/Game/WTIIN/Model/Actor/SM_NewBush.SM_NewBush'"));
    if (MeshAsset.Succeeded())
    {
        BushInstances->SetStaticMesh(MeshAsset.Object);
    }

    // 머터리얼 세팅
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MIAsset(
        TEXT("/Game/WTIIN/Model/Actor/MI_NewBush.MI_NewBush"));
    if (MIAsset.Succeeded())
    {
        BushInstances->SetMaterial(0, MIAsset.Object);
        UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] Assigned MI asset: %s"), *MIAsset.Object->GetName());
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[WTBushCluster] Failed to find MI_BushInstanced"));
    }

    // CustomDataFloats 세팅 로그
    BushInstances->NumCustomDataFloats = 1;
    UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] NumCustomDataFloats = %d"), BushInstances->NumCustomDataFloats);
}

void AWTBushCluster::PostInitializeComponents()
{
    Super::PostInitializeComponents();

    // 다이나믹 머터리얼 생성
    if (!HasAnyFlags(RF_ClassDefaultObject))
    {
        DynamicMaterial = BushInstances->CreateDynamicMaterialInstance(0);
    }
}

void AWTBushCluster::BuildInstances()
{
    // ClusterVolume 내부를 구성해주는 함수

    BushInstances->ClearInstances();
    InstancePositions.Empty();
    InstanceOpacities.Empty();

    CountX = GridCountX;
    CountY = GridCountY;

    // 1) 메쉬 바운드 가져오기
    FVector MeshExt = BushInstances->GetStaticMesh()
        ? BushInstances->GetStaticMesh()->GetBounds().BoxExtent
        : FVector(50.f);
    FVector MeshSize = MeshExt * 2.f;

    // 2) 박스 Extent 재계산: X/Y는 기존, Z는 메쉬 반높이로
    float HalfX = MeshSize.X * CountX * 0.5f;
    float HalfY = MeshSize.Y * CountY * 0.5f;

    FVector NewExtents(HalfX, HalfY, MeshExt.Z);
    ClusterVolume->SetBoxExtent(NewExtents, true);

    // 3) 인스턴스 배치: Z 위치도 메쉬 바닥이 지면에 닿도록 MeshExt.Z
    for (int32 y = 0; y < CountY; ++y)
    {
        for (int32 x = 0; x < CountX; ++x)
        {
            FVector Loc;
            Loc.X = -HalfX + MeshSize.X * 0.5f + x * MeshSize.X;
            Loc.Y = -HalfY + MeshSize.Y * 0.5f + y * MeshSize.Y;
            Loc.Z = -MeshSize.Z * 0.5;  // 로컬 Z=0(지면) 위로 반높이만큼 올리기
            InstancePositions.Add(Loc);
            InstanceOpacities.Add(1.0f);
            BushInstances->AddInstance(FTransform(Loc));
        }
    }

    RefreshInstanceColors();
    UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] BuildInstances() complete (%dx%d)"),
        CountX, CountY);
}

void AWTBushCluster::OnConstruction(const FTransform& Transform)
{
    // 에디터에서 변경될때 호출되는 함수
    Super::OnConstruction(Transform);

    if (!DynamicMaterial)
        DynamicMaterial = BushInstances->CreateDynamicMaterialInstance(0);

    BuildInstances();
    UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] OnConstruction (editor)"));
}

void AWTBushCluster::BeginPlay()
{
    Super::BeginPlay();

    // 런타임에도 부쉬가 구성되도록 BeginPlay에서도 BuildInstances() 호출 필요
    BuildInstances(); 
    UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] BeginPlay (runtime)"));

    // WTBush 처럼 0.1초마다 “완전 오버랩” 검사  
    GetWorldTimerManager().SetTimer(
        ProcessedCharactersManageHandle,
        this, &AWTBushCluster::ManageProcessedCharacters,
        0.1f, true
    );
}

void AWTBushCluster::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (OverlappingCharacters.IsEmpty())
    {
        if (bHadOverlap)
        {
            // 겹침이 완전히 끝났을 때 한 번만 복원
            for (int32 i = 0; i < InstanceOpacities.Num(); ++i)
            {
                InstanceOpacities[i] = DefaultOpacity;
            }
            RefreshInstanceColors();
            bHadOverlap = false;
        }
    }
    else
    {
        // 부쉬 안에 플레이어가 있으면 매 Tick마다 셀 재계산
        RecalculateOpacities();
        bHadOverlap = true;
    }
}

void AWTBushCluster::OnClusterBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (auto* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        OverlappingCharacters.Add(Char);
        // 퇴장 시에도 관리 대상에서 빼기
        if (ProcessedCharacters.Remove(Char) > 0)
            ApplyExit(Char);
        bNeedsRefresh = true;
    }
}

void AWTBushCluster::OnClusterEndOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32)
{
    if (auto* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        OverlappingCharacters.Remove(Char);
        bNeedsRefresh = true;
    }
}

bool AWTBushCluster::ComputeCellIndex(const FVector& WorldLocation, int32& OutX, int32& OutY) const
{
    FVector Local = GetActorTransform().InverseTransformPosition(WorldLocation);
    FVector BoxExt = ClusterVolume->GetScaledBoxExtent();
    FVector MeshSize = BushInstances->GetStaticMesh()->GetBounds().BoxExtent * 2.0f;

    float StartX = -BoxExt.X;  
    float StartY = -BoxExt.Y;

    int32 X = FMath::FloorToInt((Local.X - StartX) / MeshSize.X);
    int32 Y = FMath::FloorToInt((Local.Y - StartY) / MeshSize.Y);

    OutX = FMath::Clamp(X, 0, CountX - 1);
    OutY = FMath::Clamp(Y, 0, CountY - 1);

    return !(Local.X < -BoxExt.X || Local.X > BoxExt.X
        || Local.Y < -BoxExt.Y || Local.Y > BoxExt.Y);
}

void AWTBushCluster::RefreshInstanceColors()
{
    if (!DynamicMaterial)
    {
        UE_LOG(LogTemp, Error, TEXT("[WTBushCluster] DynamicMaterial is null in RefreshInstanceColors!"));
        return;
    }

    // InstanceOpacities 배열에 각 인덱스별 float(0.0~1.0)가 들어 있다고 가정
    for (int32 i = 0; i < InstanceOpacities.Num(); ++i)
    {
        float Op = InstanceOpacities[i];
        TArray<float> Data; // 1개 요소짜리 배열 생성
        Data.Add(Op);
        bool bResult = BushInstances->SetCustomData(i, Data, false);  // (인스턴스 인덱스, 커스텀데이터 배열, bMarkRenderStateDirty=false)
        UE_LOG(LogTemp, Verbose, TEXT("[WTBushCluster] SetCustomData idx=%d, Opacity=%.2f, result=%s"),
            i, Op, bResult ? TEXT("OK") : TEXT("Failed"));
    }
    BushInstances->MarkRenderStateDirty();
    //UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] MarkRenderStateDirty called"));
}

void AWTBushCluster::RecalculateOpacities()
{
    // 1) 로컬 플레이어(뷰어)의 팀 정보 가져오기
    uint8 bViewerTeam = 0;
    if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
    {
        if (auto* VPSI = Cast<IWTPlayerStateInterface>(PC->PlayerState))
            bViewerTeam = VPSI->GetTeam();
    }

    // 2) 모든 인스턴스를 불투명 상태로 초기화
    for (int32 i = 0; i < InstanceOpacities.Num(); ++i)
        InstanceOpacities[i] = DefaultOpacity;

    // 3) 중첩된 캐릭터 중, 아군에 대해서만 3×3 블록을 BaseFadeOpacity로 반투명 처리
    for (auto& WeakPtr : OverlappingCharacters)
    {
        if (AWTCharacterBase* Char = WeakPtr.Get())
        {
            if (Char->GetTeam() != bViewerTeam)
                continue;   // 적팀은 무시

            int32 cx, cy;
            if (!ComputeCellIndex(Char->GetActorLocation(), cx, cy))
                continue;

            for (int32 y = FMath::Max(0, cy - 1); y <= FMath::Min(CountY - 1, cy + 1); ++y)
                for (int32 x = FMath::Max(0, cx - 1); x <= FMath::Min(CountX - 1, cx + 1); ++x)
                {
                    int32 idx = y * CountX + x;
                    InstanceOpacities[idx] = FMath::Min(InstanceOpacities[idx], BaseFadeOpacity);
                }
        }
    }

    // 4) 머티리얼에 반영
    RefreshInstanceColors();
}

bool AWTBushCluster::IsCapsuleFullyInside(AWTCharacterBase* Char) const
{
    UCapsuleComponent* Cap = Char->FindComponentByClass<UCapsuleComponent>();
    if (!Cap) return false;

    // 박스 AABB (2D)
    FVector C = ClusterVolume->GetComponentLocation();
    FVector E = ClusterVolume->GetScaledBoxExtent();
    float MinX = C.X - E.X, MaxX = C.X + E.X;
    float MinY = C.Y - E.Y, MaxY = C.Y + E.Y;
    constexpr float Margin = 5.0f;
    MinX -= Margin; MinY -= Margin; MaxX += Margin; MaxY += Margin;

    // 캡슐 중심·반지름
    FVector Center = Cap->GetComponentLocation();
    float   R = Cap->GetScaledCapsuleRadius();

    bool bInX = (Center.X - R) >= MinX && (Center.X + R) <= MaxX;
    bool bInY = (Center.Y - R) >= MinY && (Center.Y + R) <= MaxY;
    return (bInX && bInY);
}

void AWTBushCluster::ApplyEnter(AWTCharacterBase* Char)
{
    // 서버 권한이면 무조건 스킵
    if (HasAuthority())
        return;

    // 로컬 플레이어 자신이면 스킵
    if (Char->IsLocallyControlled())
        return;

    // "완전 오버랩"된 순간에 상대팀 플레이어게만 숨기기
    // 인터페이스 대신 CharacterBase의 GetTeam으로 비교(시점 문제)
    auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    auto* Self = PC ? Cast<AWTCharacterBase>(PC->GetPawn()) : nullptr;
    uint8 ViewerTeam = Self ? Self->GetTeam() : 0;
    uint8 CharTeam = Char->GetTeam();

    // 적팀일 때만 숨기기
    if (CharTeam != ViewerTeam)
    {
        Char->SetActorHiddenInGame(true);
        Char->SetOverlayBarVisibility(ESlateVisibility::Hidden);
    }
}

void AWTBushCluster::ApplyExit(AWTCharacterBase* Char)
{
    // 나갈 때: 다시 보이기
    Char->SetActorHiddenInGame(false);
    Char->SetOverlayBarVisibility(ESlateVisibility::Visible);

}

void AWTBushCluster::ManageProcessedCharacters()
{
    // 서버에선 FullyInside 처리하지 않도록
    if (HasAuthority())
        return;

    for (int32 i = OverlappingCharacters.Num() - 1; i >= 0; --i)
    {
        AWTCharacterBase* Char = OverlappingCharacters[i].Get();
        if (!Char) { OverlappingCharacters.RemoveAt(i); continue; }

        bool bInside = IsCapsuleFullyInside(Char);
        bool bProcessed = ProcessedCharacters.Contains(Char);

        if (bInside && !bProcessed)
        {
            ApplyEnter(Char);
            ProcessedCharacters.Add(Char);
        }
        else if (!bInside && bProcessed)
        {
            ApplyExit(Char);
            ProcessedCharacters.Remove(Char);
        }
    }
}