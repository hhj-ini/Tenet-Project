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
    TimeSinceLastSnapshot = 0.f;  // 마지막 스냅샷 이후 경과 시간
    SnapshotInterval = 0.1f;      // 스냅샷 캡처 간격 (0.1초)
    bForceZeroEnergy = false;    

    // 기본 설정: 6초 동안 되감기, 6초 분량의 스냅샷 저장
    RewindSeconds = 6.0f;
    StoredSnapshotTime = 6.0f;
}

void UWTRewindComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UWTRewindComponent::SetForceZeroEnergy(bool bForce)
{
    bForceZeroEnergy = bForce;
}

void UWTRewindComponent::DisableOwnerInput()
{
    if (AActor* Owner = GetOwner())
    {
        if (APawn* PawnOwner = Cast<APawn>(Owner))
        {
            if (APlayerController* PC = Cast<APlayerController>(PawnOwner->GetController()))
            {
                // PC를 사용하여 입력을 차단합니다.
                OwnerPC = PC;
                PC->DisableInput(PC);
            }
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
void UWTRewindComponent::StartRewind(const FWTRewindState& /*TargetState*/)
{
    if (AActor* Owner = GetOwner())
    {
        RewindDuration = RewindSeconds;
        RewindElapsedTime = 0.f;
        bIsRewinding = true;

        // 입력 차단 (Owner가 Pawn인 경우)
        if (APawn* PawnOwner = Cast<APawn>(Owner))
        {
            if (APlayerController* PC = Cast<APlayerController>(PawnOwner->GetController()))
            {
                OwnerPC = PC;
                PC->DisableInput(PC);
            }
        }
    }
}

void UWTRewindComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    // 리와인드 중이 아닐 때: 정해진 간격마다 스냅샷 캡처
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
            // 최신 스냅샷 인덱스: SnapshotCount - 1, 가장 오래된 스냅샷: 인덱스 0
            float fIndex = (SnapshotCount - 1) - (Alpha * (SnapshotCount - 1));
            int32 LowerIndex = FMath::FloorToInt(fIndex);
            int32 UpperIndex = FMath::Clamp(LowerIndex + 1, 0, SnapshotCount - 1);
            float Fraction = fIndex - LowerIndex;

            const FWTRewindState& LowerSnapshot = Snapshots[LowerIndex];
            const FWTRewindState& UpperSnapshot = Snapshots[UpperIndex];

            FVector NewLocation = FMath::Lerp(LowerSnapshot.Location, UpperSnapshot.Location, Fraction);
            FQuat NewRotation = FQuat::Slerp(FQuat(LowerSnapshot.Rotation), FQuat(UpperSnapshot.Rotation), Fraction);

            if (AActor* Owner = GetOwner())
            {
                Owner->SetActorLocation(NewLocation);
                Owner->SetActorRotation(NewRotation);
            }

            // HP, Energy 보간
            if (AActor* Owner = GetOwner())
            {
                if (UWTCharacterStatComponent* StatComp = Owner->FindComponentByClass<UWTCharacterStatComponent>())
                {
                    float NewHP = FMath::Lerp(LowerSnapshot.HP, UpperSnapshot.HP, Fraction);
                    StatComp->SetHp(NewHP);

                    if (bForceZeroEnergy)
                    {
                        StatComp->SetEnergy(0.0f);
                    }
                    else
                    {
                        float NewEnergy = FMath::Lerp(LowerSnapshot.Energy, UpperSnapshot.Energy, Fraction);
                        StatComp->SetEnergy(NewEnergy);
                    }
                }
            }
        }

        if (RewindElapsedTime >= RewindDuration)
        {
            bIsRewinding = false;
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
            // 배열에 아무것도 들어있지 않을 때 (디폴트 값)
            NewState.HP = 100.f;
            NewState.Energy = 50.f;
        }

        // 6초 분량 스냅샷 (0.1초 간격)
        const int32 MaxSnapshotCount = FMath::CeilToInt(6.f / SnapshotInterval);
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
