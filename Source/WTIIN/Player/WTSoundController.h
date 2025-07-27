// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "WTSoundController.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTSoundController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AWTSoundController();
	
public:
	void PlaySelectLevelSound();
	void PlayMatchingCompleteSound();
	void PlayNextScriptSound();
	void PlayClickNextButtonSound();
	void PlaySelectCharacterSound();
	void PlayFixCharacterSound();
	void PlayAlreadySelectedSound();
	void PlayKillLogSound();
	void PlayGameOverSound();

public:
	UPROPERTY()
	USoundBase* SelectLevelSound;

	UPROPERTY()
	USoundBase* MatchingCompleteSound;

	UPROPERTY()
	USoundBase* NextScriptSound;
	
	UPROPERTY()
	USoundBase* ClickNextButtonSound;

	UPROPERTY()
	USoundBase* SelectCharacterSound;

	UPROPERTY()
	USoundBase* FixCharacterSound;

	UPROPERTY()
	USoundBase* AlreadySelectedSound;

	UPROPERTY()
	USoundBase* KillLogSound;

	UPROPERTY()
	USoundBase* GameOverSound;
};
