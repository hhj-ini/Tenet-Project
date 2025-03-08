// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayer.h"
#include "WTCharacterPlayerRanged.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterPlayerRanged : public AWTCharacterPlayer
{
	GENERATED_BODY()
	
public:
	AWTCharacterPlayerRanged();

protected:
	void BeginPlay();

public:
	//virtual void AttackWithDirection(float AttackAngleDegrees) override;
};
