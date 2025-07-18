// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterPlayable/WTCharacterTabi.h"
#include "WTTutorialEnemyCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTutorialEnemyDiedSignature, AWTTutorialEnemyCharacter*, DeadCharacter);

/**
 * 
 */
UCLASS()
class WTIIN_API AWTTutorialEnemyCharacter : public AWTCharacterTabi
{
	GENERATED_BODY()
	
public:
	AWTTutorialEnemyCharacter();

	void SetPracticeMode(bool Mode) { bIsPracticeMode = Mode; }

protected:
	virtual void BeginPlay() override;
	
public:
	UPROPERTY()
	FOnTutorialEnemyDiedSignature OnTutorialEnemyDied;

private:
	FTimerHandle HandleHPTimerHandle;

	uint8 bIsPracticeMode : 1;

	void OnRespawnTimeExpired() override; // 부활 하지 않도록 기능 삭제

	void SetDead() override;

	void SetHPMax();
};
