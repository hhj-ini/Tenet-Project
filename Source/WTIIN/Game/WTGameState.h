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

	void NotifyPlayerJoined(APlayerState* InPlayerState);

protected:
	// Timer Section
	FTimerHandle TimerHandle;

public:
	UPROPERTY(ReplicatedUsing = OnRep_RemainingTime);
	float RemainingTime = 180.0f;	// 원래는 180.0f. 디버깅용으로 30초

	UPROPERTY(ReplicatedUsing = OnRep_SelectCharacterRemainingTime)
	float SelectCharacterRemainingTime = 15.0f;

private:
	UFUNCTION()
	void OnRep_RemainingTime();

	UFUNCTION()
	void OnRep_SelectCharacterRemainingTime();

// Team Score Section
public:
	UPROPERTY(ReplicatedUsing = OnRep_RedTeamScore)
	uint8 RedTeamScore;

	UPROPERTY(ReplicatedUsing = OnRep_BlueTeamScore)
	uint8 BlueTeamScore;

private:
	UFUNCTION()
	void OnRep_RedTeamScore();

	UFUNCTION()
	void OnRep_BlueTeamScore();

public:
	bool GetGameResult(uint8 InTeam);

// Character Select Button Remote Section
public:
	UPROPERTY()
	uint8 RedButtonState;

	UPROPERTY()
	uint8 BlueButtonState;

private:
	UPROPERTY()
	TArray<TObjectPtr<APlayerState>> JoinedPlayerArray;
};
