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

public:
	// 대상에게 효과를 적용합니다.
	virtual void ApplyEffect_Implementation(AActor* Target) override;
	
	virtual FName GetEffectType() const override { return FName("Resurrection"); }
};
