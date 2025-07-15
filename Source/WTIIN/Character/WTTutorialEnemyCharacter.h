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

protected:
	virtual void BeginPlay() override;
	
public:
	UPROPERTY()
	FOnTutorialEnemyDiedSignature OnTutorialEnemyDied;

	void SetDead() override;
	
	void OnRespawnTimeExpired() override; // 부활 하지 않도록 기능 삭제

};
