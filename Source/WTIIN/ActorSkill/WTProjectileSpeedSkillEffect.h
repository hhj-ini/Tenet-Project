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

	void BeginDestroy();

protected:
	// 각 투사체의 원래 ProjectileSpeed를 저장하는 맵
	TMap<AActor*, float> OriginalProjectileSpeedMap;
	// 각 투사체에 효과가 적용된 시각을 저장하는 맵
	TMap<AActor*, float> EffectStartTimes;

	// 효과 제거를 지연시킬 시간 (초)
	UPROPERTY(EditDefaultsOnly, Category = "SkillEffect")
	float LockDuration = 0.5f;

private:
	// 타이머 핸들 보관 (ClearTimer 에 필요)
	TMap<AActor*, FTimerHandle> ResetTimerHandles;

	// 실제 복원 로직 (UFUNCTION 으로 바인딩)
	UFUNCTION()
	void ResetProjectileSpeed_Internal(AActor* Target);
};
