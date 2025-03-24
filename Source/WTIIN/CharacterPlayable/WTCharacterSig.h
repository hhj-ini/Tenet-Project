// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "WTCharacterSig.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterSig : public AWTCharacterPlayerRanged
{
	GENERATED_BODY()

public:
	AWTCharacterSig();

	virtual void AttackHitCheck() override;

private:
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerRPCSigAttack(FVector_NetQuantize IndicatorLocation);
	
};
