// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorSkill/WTSkillStatusEffect.h"
#include "WTFreezeSkillEffect.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTFreezeSkillEffect : public UWTSkillStatusEffect
{
	GENERATED_BODY()

public:
	// 대상에 Freeze 효과를 적용합니다.
	virtual void ApplyEffect_Implementation(AActor* Target) override;

	// Freeze 효과를 제거합니다.
	virtual void RemoveEffect_Implementation(AActor* Target) override;

	virtual FName GetEffectType() const override { return FName("Freeze"); }

	UPROPERTY()
	float FreezeProjectileDelay = 0.1f;
};
