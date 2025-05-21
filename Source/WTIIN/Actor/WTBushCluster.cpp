// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBushCluster.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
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

    if (!HasAnyFlags(RF_ClassDefaultObject))
    {
        DynamicMaterial = BushInstances->CreateDynamicMaterialInstance(0);
    }
}

void AWTBushCluster::BuildInstances()
{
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
    Super::OnConstruction(Transform);
    UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] OnConstruction (editor)"));

    if (!DynamicMaterial)
        DynamicMaterial = BushInstances->CreateDynamicMaterialInstance(0);

    BuildInstances();
}

void AWTBushCluster::BeginPlay()
{
    Super::BeginPlay();
    UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] BeginPlay (runtime)"));
    BuildInstances();
}

void AWTBushCluster::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AWTBushCluster::OnClusterBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (auto* Char = Cast<AWTCharacterBase>(OtherActor))
        UpdateFadeForCharacter(Char, true);
}

void AWTBushCluster::OnClusterEndOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32)
{
    if (auto* Char = Cast<AWTCharacterBase>(OtherActor))
        UpdateFadeForCharacter(Char, false);
}

void AWTBushCluster::UpdateFadeForCharacter(AWTCharacterBase* Char, bool bFade)
{
    int32 cx, cy;
    if (!ComputeCellIndex(Char->GetActorLocation(), cx, cy)) return;
    float Op = bFade ? 0.3f : 1.0f;
    FadeCells(cx, cy, Op); // 주변 3×3 셀 Opacity를 설정
    RefreshInstanceColors();     // 실제 머티리얼에 반영
}

bool AWTBushCluster::ComputeCellIndex(const FVector& WorldLocation, int32& OutX, int32& OutY) const
{
    // 캐릭터의 위치로 격자 셀 X/Y 인덱스를 얻음
    FVector Local = GetActorTransform().InverseTransformPosition(WorldLocation);
    FVector MeshExt = BushInstances->GetStaticMesh()->GetBounds().BoxExtent;
    FVector MeshSize = MeshExt * 2.f;
    FVector BoxExt = ClusterVolume->GetScaledBoxExtent();

    float StartX = -BoxExt.X + MeshSize.X * 0.5f;
    float StartY = -BoxExt.Y + MeshSize.Y * 0.5f;
    OutX = FMath::FloorToInt((Local.X - StartX) / MeshSize.X);
    OutY = FMath::FloorToInt((Local.Y - StartY) / MeshSize.Y);
    return !(OutX < 0 || OutX >= CountX || OutY < 0 || OutY >= CountY);
}

void AWTBushCluster::FadeCells(int32 CenterX, int32 CenterY, float NewOpacity)
{
    for (int32 y = FMath::Max(0, CenterY - 1); y <= FMath::Min(CountY - 1, CenterY + 1); ++y)
        for (int32 x = FMath::Max(0, CenterX - 1); x <= FMath::Min(CountX - 1, CenterX + 1); ++x)
        {
            int32 idx = y * CountX + x;
            InstanceOpacities[idx] = NewOpacity;
        }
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
        // 1개 요소짜리 배열 생성
        TArray<float> Data; 
        Data.Add(Op);
        // (인스턴스 인덱스, 커스텀데이터 배열, bMarkRenderStateDirty=false)
        bool bResult = BushInstances->SetCustomData(i, Data, false);
        UE_LOG(LogTemp, Verbose, TEXT("[WTBushCluster] SetCustomData idx=%d, Opacity=%.2f, result=%s"),
            i, Op, bResult ? TEXT("OK") : TEXT("Failed"));
    }
    BushInstances->MarkRenderStateDirty();
    BushInstances->MarkRenderStateDirty();
    UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] MarkRenderStateDirty called"));
}