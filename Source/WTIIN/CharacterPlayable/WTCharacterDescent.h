// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "WTCharacterDescent.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterDescent : public AWTCharacterPlayerRanged
{
	GENERATED_BODY()

public:
	AWTCharacterDescent();

	float GetSkillRange() const;
	float GetSkillSize() const;

protected:
	float SkillRange = 500.f;
	float SkillSize = 700.f;
};
