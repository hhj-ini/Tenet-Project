// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WTEnum.h"
#include "WTPlayerControllerInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UWTPlayerControllerInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class WTIIN_API IWTPlayerControllerInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void SetAttackWidgetInput(bool NewState) = 0;
	virtual void SetSkillWidgetInput(bool NewState) = 0;
	virtual void SetMoveWidgetInput(bool NewState) = 0;
	virtual void SetControllerInput(bool NewState) = 0;
	virtual FVector GetCachedSkillRemote() = 0;
	virtual void SetTopBarImage() = 0;
	virtual void UpdateTeamScore(uint8 RedTeamScore, uint8 BlueTeamScore) = 0;
	virtual FVector GetFinalAttackIndicatorLocation() const = 0;
	virtual void SetCharacterSelectButton(uint8 InButtonState, class AWTPlayerState* InWTPlayerState) = 0;
	virtual void UpdateSelectCharacterRemainingTime(float InNewTime) = 0;
	virtual void UpdateSelectCharacterConfirmedImage(APlayerState* InPlayerState) = 0;
	virtual void ShowResultWidget(bool InResult) = 0;
};
