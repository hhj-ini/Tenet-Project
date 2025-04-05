#include "WTRewindComponent.h"
#include "GameFramework/Actor.h"
#include "GameFramework/PlayerController.h"
#include "CharacterStat/WTCharacterStatComponent.h"

UWTRewindComponent::UWTRewindComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    bIsRewinding = false;
    RewindDuration = 0.f;
    RewindElapsedTime = 0.f;
    OwnerPC = nullptr;
    TimeSinceLastSnapshot = 0.f;          // 추가: 마지막 스냅샷 이후 경과 시간
    SnapshotInterval = 0.1f;              // 추가: 스냅샷 캡처 간격 (0.1초)
}

void UWTRewindComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UWTRewindComponent::DisableOwnerInput()
{
    if (AActor* Owner = GetOwner())
    {
        if (APlayerController* PC = Cast<APlayerController>(Owner->GetInstigatorController()))
        {
            OwnerPC = PC;
            PC->DisableInput(PC);
        }
    }
}

void UWTRewindComponent::EnableOwnerInput()
{
    if (OwnerPC)
    {
        OwnerPC->EnableInput(OwnerPC);
        OwnerPC = nullptr;
    }
}

// StartRewind는 기존 보간 변수들을 제거하고, 리와인드 duration만 설정합니다.
void UWTRewindComponent::StartRewind(const FWTRewindState& /*TargetState*/, float Duration)
{
    if (AActor* Owner = GetOwner())
    {
        // 기존 보간 변수들은 사용하지 않으므로 제거합니다.
        RewindDuration = Duration;
        RewindElapsedTime = 0.f;
        bIsRewinding = true;

        // 리와인드 시작 시 캡처된 스냅샷 배열은 그대로 사용하거나 초기화할 수 있습니다.
        // 예) Snapshots.Empty();

        DisableOwnerInput();
    }
}

void UWTRewindComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    // 리와인드 중이 아니면 정해진 간격으로 스냅샷을 캡처합니다.
    if (!bIsRewinding)
    {
        TimeSinceLastSnapshot += DeltaTime;
        if (TimeSinceLastSnapshot >= SnapshotInterval)
        {
            CaptureSnapshot();
            TimeSinceLastSnapshot = 0.f;
        }
    }

    if (bIsRewinding)
    {
        RewindElapsedTime += DeltaTime;
        float Alpha = FMath::Clamp(RewindElapsedTime / RewindDuration, 0.f, 1.f);

        int32 SnapshotCount = Snapshots.Num();
        if (SnapshotCount > 0)
        {
            // Alpha가 0일 때 최신 스냅샷, 1일 때 가장 오래된 스냅샷을 사용하도록 역순 인덱스 계산
            int32 Index = FMath::Clamp(SnapshotCount - 1 - FMath::FloorToInt(Alpha * (SnapshotCount - 1)), 0, SnapshotCount - 1);
            const FWTRewindState& CurrentSnapshot = Snapshots[Index];

            if (AActor* Owner = GetOwner())
            {
                Owner->SetActorLocation(CurrentSnapshot.Location);
                Owner->SetActorRotation(CurrentSnapshot.Rotation);
            }

            if (AActor* Owner = GetOwner())
            {
                if (UWTCharacterStatComponent* StatComp = Owner->FindComponentByClass<UWTCharacterStatComponent>())
                {
                    // 스냅샷에 기록된 HP와 Energy를 그대로 적용합니다.
                    StatComp->SetHp(CurrentSnapshot.HP);
                    StatComp->SetEnergy(CurrentSnapshot.Energy);
                }
            }
        }
        else
        {
            // Snapshots 배열이 비어있는 경우: 원하는 처리(예: 아무것도 하지 않음)를 할 수 있습니다.
        }

        if (RewindElapsedTime >= RewindDuration)
        {
            bIsRewinding = false;
            // 리와인드 완료 후 스냅샷 배열 초기화(필요시)
            Snapshots.Empty();
            EnableOwnerInput();
        }
    }
}

void UWTRewindComponent::CaptureSnapshot()
{
    if (AActor* Owner = GetOwner())
    {
        FWTRewindState NewState;
        NewState.TimeStamp = Owner->GetWorld()->GetTimeSeconds();
        NewState.Location = Owner->GetActorLocation();
        NewState.Rotation = Owner->GetActorRotation();

        if (UWTCharacterStatComponent* StatComp = Owner->FindComponentByClass<UWTCharacterStatComponent>())
        {
            NewState.HP = StatComp->GetCurrentHp();
            NewState.Energy = StatComp->GetCurrentEnergy();
        }
        else
        {
            NewState.HP = 100.f;
            NewState.Energy = 50.f;
        }

        // 3초 분량 스냅샷 (최대 약 30개, 0.1초 간격)
        const int32 MaxSnapshotCount = FMath::CeilToInt(3.f / SnapshotInterval);
        if (Snapshots.Num() >= MaxSnapshotCount)
        {
            Snapshots.RemoveAt(0);
        }
        Snapshots.Add(NewState);
    }
}

FWTRewindState UWTRewindComponent::GetSnapshotAtTime(float QueryTime) const
{
    FWTRewindState ClosestSnapshot;
    float MinTimeDiff = FLT_MAX;
    for (const FWTRewindState& State : Snapshots)
    {
        float Diff = FMath::Abs(State.TimeStamp - QueryTime);
        if (Diff < MinTimeDiff)
        {
            MinTimeDiff = Diff;
            ClosestSnapshot = State;
        }
    }
    return ClosestSnapshot;
}
