// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerMelee.h"
#include "WTCharacterPlayerTabi.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterPlayerTabi : public AWTCharacterPlayerMelee
{
	GENERATED_BODY()

public:
	AWTCharacterPlayerTabi();

protected:
	void BeginPlay();

public:

	virtual void Attack() override;
};
