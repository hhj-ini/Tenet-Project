// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Actor/WTRewindState.h"
#include "WTRewindComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WTIIN_API UWTRewindComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UWTRewindComponent();

protected:
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    // 저장할 스냅샷 버퍼, 예: 최대 3초 동안의 데이터를 저장 (예: 30개)
    UPROPERTY()
    TArray<FWTRewindState> Snapshots;

    // 스냅샷 저장 주기 (예: 0.1초)
    UPROPERTY(EditDefaultsOnly, Category = "Rewind")
    float SnapshotInterval;

    // 시간 누적
    float TimeSinceLastSnapshot;

public:
    // 현재 시간(예: 3초 전)의 스냅샷을 반환
    FWTRewindState GetSnapshotAtTime(float QueryTime) const;

    // 컴포넌트가 부착된 액터의 상태를 캡처하여 스냅샷으로 저장합니다.
    void CaptureSnapshot();
};
