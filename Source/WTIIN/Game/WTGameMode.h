// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Interface/WTGameInterface.h"
#include "WTGameMode.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTGameMode : public AGameModeBase, public IWTGameInterface
{
	GENERATED_BODY()
	
public:
	AWTGameMode();
	virtual void OnPlayerKilled(AController* KillerController, AController* DeadController, APawn* KillerCharacter) override;
	virtual void StartPlay() override;
	virtual FTransform GetPlayerStartTransform(APlayerState* InPlayerState) const override;

	void RestartPlayer(AController* NewPlayer);

protected:
	virtual void PostInitializeComponents() override;
	void BeginPlay();
	virtual void GameTimerUpdate() override;

	UClass* GetDefaultPawnClassForController(AController* Controller);

	FTimerHandle InGameTimerHandle;

private:
	TArray<TObjectPtr<class AWTPlayerStart>> RedTeamStartArray;
	TArray<TObjectPtr<class AWTPlayerStart>> BlueTeamStartArray;
};
