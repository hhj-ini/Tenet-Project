// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterStat/WTRewindComponent.h"
#include "Actor/WTRewindState.h"
#include "Interface/WTRewindableInterface.h"

// Sets default values for this component's properties
UWTRewindComponent::UWTRewindComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	SnapshotInterval = 0.1f;
	TimeSinceLastSnapshot = 0.f;
}


// Called when the game starts
void UWTRewindComponent::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UWTRewindComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TimeSinceLastSnapshot += DeltaTime;
	if (TimeSinceLastSnapshot >= SnapshotInterval)
	{
		CaptureSnapshot();
		TimeSinceLastSnapshot = 0.f;
	}
}

FWTRewindState UWTRewindComponent::GetSnapshotAtTime(float QueryTime) const
{
    // QueryTime 예: 현재 시간 - 3초
   // Snapshots가 시간 순서대로 저장되었으므로, 가장 최근 스냅샷 중 조건에 맞는(또는 가장 근접한) 값을 찾습니다.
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

void UWTRewindComponent::CaptureSnapshot()
{
    if (AActor* Owner = GetOwner())
    {
        FWTRewindState NewState;
        NewState.TimeStamp = Owner->GetWorld()->GetTimeSeconds();
        NewState.Location = Owner->GetActorLocation();
        NewState.Rotation = Owner->GetActorRotation();

        // 캐릭터의 스탯 정보를 가져오는 방식은 해당 액터에 따라 다름 (예: IRewindable 인터페이스 또는 컴포넌트를 통해)
        // 예시로, 액터에 IRewindable가 구현되어 있다면:
        if (Owner->GetClass()->ImplementsInterface(UWTRewindableInterface::StaticClass()))
        {
            // 여기서는 임의의 HP, Energy 값을 넣습니다.
            // 실제로는 해당 액터의 상태 컴포넌트에서 값을 읽어오도록 구현해야 합니다.
            NewState.HP = 100.f; // 예제 값
            NewState.Energy = 50.f; // 예제 값
        }

        // 스냅샷 버퍼에 추가 (최대 3초 분량 저장, 즉 최대 SnapshotCount 개)
        const int32 MaxSnapshotCount = FMath::CeilToInt(3.f / SnapshotInterval);
        if (Snapshots.Num() >= MaxSnapshotCount)
        {
            Snapshots.RemoveAt(0);
        }
        Snapshots.Add(NewState);
    }
}

