// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorSkill/WTSkillStatusEffect.h"
#include "WTProjectileSpeedSkillEffect.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTProjectileSpeedSkillEffect : public UWTSkillStatusEffect
{
	GENERATED_BODY()
	
public:
	// 대상에게 효과를 적용합니다.
	virtual void ApplyEffect_Implementation(AActor* Target) override;

	// 대상에게 효과를 제거합니다.
	virtual void RemoveEffect_Implementation(AActor* Target) override;

	// 매 프레임 효과를 업데이트 합니다.
	virtual void TickEffect_Implementation(AActor* Target, float DeltaTime, AActor* SkillOwner);

	virtual FName GetEffectType() const override { return FName("ProjectileSpeed"); }

	
};
