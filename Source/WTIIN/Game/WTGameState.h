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

	UPROPERTY(ReplicatedUsing = OnRep_SelectCharacterRemainingTime)
	float SelectCharacterRemainingTime = 30.0f;

private:
	UFUNCTION()
	void OnRep_SelectCharacterRemainingTime();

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
};
