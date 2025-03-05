// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerMelee.h"
#include "WTCharacterSley.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterSley : public AWTCharacterPlayerMelee
{
	GENERATED_BODY()

public:
	AWTCharacterSley();

protected:
	virtual void BeginPlay() override;
	virtual void MeleeAttackHitCheck() override;
	virtual void ExecuteSkill() override {};
	
};
