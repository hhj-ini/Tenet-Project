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
#include "TimerManager.h"

AWTBushCluster::AWTBushCluster()
{
    BushInstances = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("BushInstances"));

    if (IsRunningDedicatedServer())
    {
        PrimaryActorTick.bCanEverTick = false;
        return;
    }
    
    BushInstances->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Script/Engine.StaticMesh'/Game/WTIIN/Model/Actor/Bush/SM_Bush.SM_Bush'"));
    if (MeshAsset.Succeeded())
    {
        BushInstances->SetStaticMesh(MeshAsset.Object);
    }

    // 부시 내부 플레이어 감지는 각자 클라이언트에서 담당
    PrimaryActorTick.bCanEverTick = true;
    ClusterVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("ClusterVolume"));
    RootComponent = ClusterVolume;
    ClusterVolume->SetCollisionObjectType(ECC_WorldDynamic);
    ClusterVolume->SetCollisionResponseToAllChannels(ECR_Overlap);
    ClusterVolume->SetGenerateOverlapEvents(true);
    ClusterVolume->OnComponentBeginOverlap.AddDynamic(this, &AWTBushCluster::OnClusterBeginOverlap);
    ClusterVolume->OnComponentEndOverlap.AddDynamic(this, &AWTBushCluster::OnClusterEndOverlap);

    // 머터리얼 세팅
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MIAsset(
        TEXT("/Game/WTIIN/Model/Actor/Bush/MI_Bush.MI_Bush"));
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
    if (IsRunningDedicatedServer())
    {
        return;
    }
    // ClusterVolume 내부를 구성해주는 함수
    BushInstances->ClearInstances();
    InstancePositions.Empty();
    InstanceOpacities.Empty();
    InstanceTargets.Empty();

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
    if (ClusterVolume)
    {
        ClusterVolume->SetBoxExtent(NewExtents, true);
    }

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
            InstanceTargets.Add(1.0f);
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

    if (IsRunningDedicatedServer())
    {
        return;
    }
    if (!DynamicMaterial)
        DynamicMaterial = BushInstances->CreateDynamicMaterialInstance(0);

    BuildInstances();
    UE_LOG(LogTemp, Log, TEXT("[WTBushCluster] OnConstruction (editor)"));
}

void AWTBushCluster::BeginPlay()
{
    Super::BeginPlay();

    if (IsRunningDedicatedServer())
    {
        return;
    }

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

    if (bIsRevealing) return;

    if (OverlappingCharacters.IsEmpty())
    {
        if (bHadOverlap)
        {
            for (int32 i = 0; i < InstanceTargets.Num(); ++i)
                InstanceTargets[i] = DefaultOpacity;
            bHadOverlap = false;
        }
    }
    else
    {
        // 부쉬 안에 플레이어가 있으면 매 Tick마다 셀 재계산
        RecalculateOpacities();
        bHadOverlap = true;
    }

    bool bDirty = false;
    for (int32 i = 0; i < InstanceOpacities.Num(); ++i)
    {
        const float Target = InstanceTargets[i];
        float NewVal = FMath::FInterpTo(InstanceOpacities[i], Target, DeltaTime, FadeSpeed);

        // 타깃에 충분히 가까우면 '딱 붙이기'
        if (FMath::IsNearlyEqual(NewVal, Target, 0.002f))
            NewVal = Target;

        if (!FMath::IsNearlyEqual(NewVal, InstanceOpacities[i], 0.0001f))
        {
            InstanceOpacities[i] = NewVal;
            bDirty = true;
        }
    }
    if (bDirty)
    {
        RefreshInstanceColors();
    }
}

void AWTBushCluster::OnClusterBeginOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32, bool, const FHitResult&)
{
    if (auto* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        OverlappingCharacters.AddUnique(Char);
        // 퇴장 시에도 관리 대상에서 빼기
      /*  if (ProcessedCharacters.Remove(Char) > 0)
            ApplyExit(Char);*/
        bNeedsRefresh = true;
    }
}

void AWTBushCluster::OnClusterEndOverlap(UPrimitiveComponent*, AActor* OtherActor,
    UPrimitiveComponent*, int32)
{
    if (auto* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        Char->SetCharOpacity(1.0f);

        // 1) 기존 로직: OverlappingCharacters 에서 제거
        OverlappingCharacters.Remove(Char);

        // 2) 완전 오버랩에서 빠져나간 경우 ApplyExit 호출
        if (ProcessedCharacters.Remove(Char) > 0)
            ApplyExit(Char);

        // 3) 부분 오버랩(fade) 상태에서 벗어날 때도 복원
        //    (로컬뷰어/적팀 캐릭터만 처리)
        auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
        auto* Self = PC ? Cast<AWTCharacterBase>(PC->GetPawn()) : nullptr;
        uint8 ViewerTeam = Self ? Self->GetTeam() : 0;

        if (Char->GetTeam() != ViewerTeam)
        {
            // fade 로 숨겨졌던 적 캐릭터 복원
            Char->SetActorHiddenInGame(false);
            Char->SetOverlayBarVisibility(ESlateVisibility::Visible);
        }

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
    if (IsRunningDedicatedServer())
    {
        return;
    }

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
    if (IsRunningDedicatedServer())
    {
        return;
    }

    if (bIsRevealing) return;

    // 1) 시청자 팀 구하기
    uint8 bViewerTeam = 0;
    if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
        if (auto* VPSI = Cast<IWTPlayerStateInterface>(PC->PlayerState))
            bViewerTeam = VPSI->GetTeam();

    // 2) 모든 인스턴스를 기본 불투명도로 복원
    for (int32 i = 0; i < InstanceOpacities.Num(); ++i)
        InstanceTargets[i] = DefaultOpacity;

    // 3) 오버랩 중인 각 캐릭터에 대해 처리
    FVector BoxExt = ClusterVolume->GetScaledBoxExtent();
    FVector MeshSize = BushInstances->GetStaticMesh()->GetBounds().BoxExtent * 2.0f;

    for (auto& WeakPtr : OverlappingCharacters)
    {
        if (AWTCharacterBase* Char = WeakPtr.Get())
        {
            // 같은 팀이 아니면 스킵
            if (Char->GetTeam() != bViewerTeam)
                continue;

            int32 cx, cy;
            // 월드 공간 위치 → (cx, cy) 셀 인덱스
            if (!ComputeCellIndex(Char->GetActorLocation(), cx, cy))
                continue;

            // (A) 완전히 내부에 있으면 3×3 블록 반투명
            if (IsCapsuleFullyInside(Char))
            {
                for (int dx = -1; dx <= 1; ++dx)
                {
                    for (int dy = -1; dy <= 1; ++dy)
                    {
                        int32 nx = FMath::Clamp(cx + dx, 0, CountX - 1);
                        int32 ny = FMath::Clamp(cy + dy, 0, CountY - 1);
                        int32 idx = ny * CountX + nx;
                        InstanceTargets[idx] = FMath::Min(InstanceTargets[idx], BaseFadeOpacity);
                    }
                }
            }
            // (B) 부분 오버랩(테두리 부쉬)일 땐 그 셀과 인접한 테두리 셀만 반투명
            else
            {
                FIntPoint Center(cx, cy);
                TArray<FIntPoint> CellsToFade;
                CellsToFade.Add(Center);

                static const FIntPoint Offsets[4] = {
                    { 1,  0},
                    {-1,  0},
                    { 0,  1},
                    { 0, -1}
                };

                auto IsBoundary = [&](int x, int y) {
                    return x == 0 || x == CountX - 1 || y == 0 || y == CountY - 1;
                    };

                for (auto& off : Offsets)
                {
                    int32 nx = cx + off.X;
                    int32 ny = cy + off.Y;
                    if (nx < 0 || nx >= CountX || ny < 0 || ny >= CountY)
                        continue;
                    if (IsBoundary(nx, ny))
                        CellsToFade.Add(FIntPoint(nx, ny));
                }

                for (auto& Pt : CellsToFade)
                {
                    int32 idx = Pt.Y * CountX + Pt.X;
                    InstanceTargets[idx] = FMath::Min(InstanceTargets[idx], BaseFadeOpacity);
                }
            }
        }
    }

    // 4) 인스턴스 머티리얼 업데이트
    //RefreshInstanceColors();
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
    if (bIsRevealing) return;

    // 서버 권한이면 무조건 스킵
    if (IsRunningDedicatedServer())
        return;

    //  아웃라인은 '본인 포함' 무조건 끄기
    Char->SetOutlineEnabled(false); // 완전 오버랩: 외곽선 OFF

    // "완전 오버랩"된 순간에 상대팀 플레이어게만 숨기기
    // 인터페이스 대신 CharacterBase의 GetTeam으로 비교(시점 문제)
    auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    auto* Self = PC ? Cast<AWTCharacterBase>(PC->GetPawn()) : nullptr;
    uint8 ViewerTeam = Self ? Self->GetTeam() : 0;
    uint8 CharTeam = Char->GetTeam();

    // 로컬 본인은 숨기지 않음, 적만 숨김
    if (!Char->IsLocallyControlled() && CharTeam != ViewerTeam)
    {
        Char->SetActorHiddenInGame(true);
        Char->SetOverlayBarVisibility(ESlateVisibility::Hidden);
    }

}

void AWTBushCluster::ApplyExit(AWTCharacterBase* Char)
{
    if (HasAuthority())
    {
        return;
    }

    if (bIsRevealing) return;

    // 나갈 때: 다시 보이기
    Char->SetActorHiddenInGame(false);
    Char->SetOverlayBarVisibility(ESlateVisibility::Visible);

    Char->SetOutlineEnabled(true);  // 완전 오버랩 해제: 외곽선 ON
}

void AWTBushCluster::ManageProcessedCharacters()
{
    // 1) 서버는 처리 안 함
    if (IsRunningDedicatedServer())
    {
        return;
    }
    if (bIsRevealing) return;

    // 2) 로컬 플레이어(Self)와 팀 정보
    auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    AWTCharacterBase* Self = PC ? Cast<AWTCharacterBase>(PC->GetPawn()) : nullptr;
    uint8 ViewerTeam = Self ? Self->GetTeam() : 0;

    // 3) "완전 오버랩" 감지 & ApplyEnter/Exit 처리
    for (int32 i = OverlappingCharacters.Num() - 1; i >= 0; --i)
    {
        AWTCharacterBase* Char = OverlappingCharacters[i].Get();
        if (!Char)
        {
            OverlappingCharacters.RemoveAt(i);
            continue;
        }

        // 완전 오버랩 검사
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

        // 자신 & 아군 반투명 처리
        if (Char->GetTeam() == ViewerTeam)
        {
            Char->SetCharOpacity(bInside ? BaseFadeOpacity : DefaultOpacity);
        }
    }

    // 4) “3×3 반투명 영역” 판정과 동일하게—각 셀의 투명도 배열(InstanceOpacities) 기준으로 적 보여주기
    for (auto& WeakPtr : OverlappingCharacters)
    {
        AWTCharacterBase* Char = WeakPtr.Get();
        if (!Char) continue;

        // 내 캐릭터(Self)와 아군은 항상 스킵
        auto* PlayerCon = UGameplayStatics::GetPlayerController(GetWorld(), 0);
        AWTCharacterBase* SelfChar = PlayerCon ? Cast<AWTCharacterBase>(PlayerCon->GetPawn()) : nullptr;
        uint8 ViewTeam = SelfChar ? SelfChar->GetTeam() : 0;
        if (Char == SelfChar || Char->GetTeam() == ViewTeam)
            continue;

        // 2-1) 이 캐릭터가 위치한 셀 인덱스 계산
        int32 CX, CY;
        if (!ComputeCellIndex(Char->GetActorLocation(), CX, CY))
        {
            // 부쉬 셀 바깥 = 부쉬 은폐 규칙 적용 대상 아님 → 보여주기
            Char->SetActorHiddenInGame(false);
            Char->SetOverlayBarVisibility(ESlateVisibility::Visible);
            continue;
        }

        int32 Idx = CY * CountX + CX;

        // 2-2) 해당 셀의 InstanceOpacity가 DefaultOpacity보다 작으면 ‘fade 영역’ → 보이기
        const float FadeEps = 0.01f;
        const bool bInFadeCell =
            InstanceTargets.IsValidIndex(Idx) &&
            (InstanceTargets[Idx] < (DefaultOpacity - FadeEps));

        Char->SetActorHiddenInGame(!bInFadeCell);
        Char->SetOverlayBarVisibility(
            bInFadeCell
            ? ESlateVisibility::Visible
            : ESlateVisibility::Hidden
        );
    }
}

void AWTBushCluster::RevealForAttack(AWTCharacterBase* Attacker, float Duration)
{
    if (IsRunningDedicatedServer())
    {
        return;
    }

    if (bIsRevealing) return;
    bIsRevealing = true;

    // 1) 공격자 위치의 셀 좌표 계산
    int32 CX, CY;
    if (!ComputeCellIndex(Attacker->GetActorLocation(), CX, CY))
    {
        bIsRevealing = false;
        return;
    }

    // 2) 3×3 셀 인덱스 수집 + 기존 opacity 백업
    TArray<int32> ToRevealCells;
    for (int32 y = FMath::Max(0, CY - 1); y <= FMath::Min(CountY - 1, CY + 1); ++y)
    {
        for (int32 x = FMath::Max(0, CX - 1); x <= FMath::Min(CountX - 1, CX + 1); ++x)
        {
            int32 Idx = y * CountX + x;
            SavedOpacities.Add(Idx, InstanceOpacities[Idx]);
            ToRevealCells.Add(Idx);
        }
    }

    // 3) 기존 fade/overlap 관리 타이머 중지
    GetWorldTimerManager().ClearTimer(ProcessedCharactersManageHandle);
    GetWorldTimerManager().ClearTimer(RevealTimerHandle);

    // 4) 그 셀들만 노출
    for (int32 Idx : ToRevealCells)
    {
        InstanceTargets[Idx] = BaseFadeOpacity;
        InstanceOpacities[Idx] = BaseFadeOpacity;
    }
    RefreshInstanceColors();

    // 5) 공격자 + "리빌 3×3 셀" 안에 실제로 위치한 같은 팀만 보여 주기
    TArray<AWTCharacterBase*> ToRevealChars;
    ToRevealChars.AddUnique(Attacker);

    for (auto& Weak : OverlappingCharacters)
    {
        AWTCharacterBase* C = Weak.Get();
        if (!C || C == Attacker) continue;
        if (C->GetTeam() != Attacker->GetTeam()) continue;

        int32 X, Y;
        if (!ComputeCellIndex(C->GetActorLocation(), X, Y)) continue;
        const int32 Idx = Y * CountX + X;
        if (ToRevealCells.Contains(Idx))          
            ToRevealChars.AddUnique(C);
    }
    
    for (auto* C : ToRevealChars)
    {
        C->SetActorHiddenInGame(false);
        C->SetOverlayBarVisibility(ESlateVisibility::Visible);
    }

    // 6) Duration 뒤에 복원
    FTimerDelegate TimerDel = FTimerDelegate::CreateLambda(
        [this, ToRevealCells, ToRevealChars]()
        {
            // 캐릭터 다시 숨김 + UI 숨기기
            uint8 LocalTeam = 0;
            if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
                LocalTeam = Cast<IWTPlayerStateInterface>(PC->PlayerState)->GetTeam();

            for (auto* C : ToRevealChars)
            {
                if (C && C->GetTeam() != LocalTeam)
                {
                    // 현재 셀 인덱스 계산
                    int32 X, Y;
                    if (ComputeCellIndex(C->GetActorLocation(), X, Y))
                    {
                        int32 Idx = Y * CountX + X;
                        // 리빌 영역(3×3)에 있으면 숨기지 않는다
                        if (ToRevealCells.Contains(Idx))
                            continue;
                    }
                    // 영역 밖에 있으면 평소대로 숨김
                    C->SetActorHiddenInGame(true);
                    C->SetOverlayBarVisibility(ESlateVisibility::Hidden);
                }
            }

            // 셀 opacity 복원
            for (int32 Idx : ToRevealCells)
            {
                float Saved = SavedOpacities[Idx];
                InstanceTargets[Idx] = Saved;
                InstanceOpacities[Idx] = Saved;
            }
            SavedOpacities.Empty();
            RefreshInstanceColors();

            // 관리 타이머 재시작
            bIsRevealing = false;
            GetWorldTimerManager().SetTimer(
                ProcessedCharactersManageHandle,
                this, &AWTBushCluster::ManageProcessedCharacters,
                0.1f, true
            );
        }
    );
    GetWorldTimerManager().SetTimer(RevealTimerHandle, TimerDel, Duration, false);

    // 한 번 즉시 호출하면 원복 프레임 지연이 줄어듭
    ManageProcessedCharacters();
}