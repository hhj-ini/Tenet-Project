// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorSkill/WTSkillStatusEffect.h"
#include "WTProjectileSpeedSkillEffect.generated.h"

UCLASS()
class WTIIN_API AWTProjectileSpeedSkillEffect : public UWTSkillStatusEffect
{
	GENERATED_BODY()
	
public:	
	virtual void ApplyEffect_Implementation(AActor* Target) override;

	virtual void RemoveEffect_Implementation(AActor* Target) override;

};
