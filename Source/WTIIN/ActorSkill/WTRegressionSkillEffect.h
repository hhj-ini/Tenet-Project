// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorSkill/WTSkillStatusEffect.h"
#include "WTRegressionSkillEffect.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTRegressionSkillEffect : public UWTSkillStatusEffect
{
	GENERATED_BODY()

public:
	virtual void ApplyEffect_Implementation(AActor* Target) override;

	virtual void RemoveEffect_Implementation(AActor* Target) override;
};
