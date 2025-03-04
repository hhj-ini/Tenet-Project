// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "WTGameState.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AWTGameState();

	virtual void BeginPlay();
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const;

protected:
	// Timer Section
	FTimerHandle TimerHandle;

	UPROPERTY(ReplicatedUsing = OnRep_RemainingTime)
	float RemainingTime = 210.0f;

	UFUNCTION()
	void OnRep_RemainingTime();

	void StartTimer();
	void UpdateTimer();
	void StopTimer();
};
