// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Interface/WTGameStateInterface.h"
#include "WTGameState.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTGameState : public AGameStateBase, public IWTGameStateInterface
{
	GENERATED_BODY()

public:
	AWTGameState();

	virtual void BeginPlay();
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const;

protected:
	// Timer Section
	FTimerHandle TimerHandle;

public:
	UPROPERTY(Replicated)
	float RemainingTime = 210.0f;

public:
	float GetRemainingTime() const;

protected:
	void StartTimer();
	void UpdateTimer();
	void StopTimer();

	// Team Score Section
public:
	UPROPERTY(ReplicatedUsing = OnRep_TeamScore)
	TArray<uint8> TeamScore;	// Team, Score

private:
	UFUNCTION()
	void OnRep_TeamScore();

// Character Select Button Remote Section
public:
	UPROPERTY()
	uint8 RedButtonState;

	UPROPERTY()
	uint8 BlueButtonState;

	UFUNCTION(Client, Reliable)
	void ClientRPCRedButtonState(uint8 InNewState);

	UFUNCTION(Client, Reliable)
	void ClientRPCBlueButtonState(uint8 InNewState);
};
