// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WTGameInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UWTGameInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class WTIIN_API IWTGameInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void OnPlayerKilled(AController* KillerController, AController* DeadController, APawn* KillerCharacter) = 0;
	virtual FTransform GetPlayerStartTransform(APlayerState* InPlayerState) const = 0;

protected:
	virtual void GameTimerUpdate() = 0;
};