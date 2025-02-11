// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterBase.h"
#include "WTCharacterNonPlayer.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterNonPlayer : public AWTCharacterBase
{
	GENERATED_BODY()
	
public:
	AWTCharacterNonPlayer();

protected:
	void SetDead() override;
	
};
