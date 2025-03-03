// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayer.h"
#include "WTCharacterPlayerMelee.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterPlayerMelee : public AWTCharacterPlayer
{
	GENERATED_BODY()

public:
	AWTCharacterPlayerMelee();

protected:
	void BeginPlay();

public:
	virtual void Attack() override;
	virtual void ExecuteSkill() override;
};
