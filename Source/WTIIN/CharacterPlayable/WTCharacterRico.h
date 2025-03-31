// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "WTCharacterRico.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterRico : public AWTCharacterPlayerRanged
{
	GENERATED_BODY()

public:
	AWTCharacterRico();

protected:
	// Rico 스킬 구현
	virtual void ExecuteSkill() override;
	
};
