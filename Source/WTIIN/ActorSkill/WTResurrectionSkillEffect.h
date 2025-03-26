// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorSkill/WTSkillStatusEffect.h"
#include "WTResurrectionSkillEffect.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTResurrectionSkillEffect : public UWTSkillStatusEffect
{
	GENERATED_BODY()
	
	virtual FName GetEffectType() const override { return FName("Resurrection"); }
};
