// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerMelee.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "WTCharacterTabi.generated.h"

UCLASS()
class WTIIN_API AWTCharacterTabi : public AWTCharacterPlayerMelee
{
	GENERATED_BODY()

public:
	AWTCharacterTabi();
	void SpawnAttackEffect();
	void PlayAttackEffect();
protected:
	virtual void BeginPlay() override;

protected:
	virtual void Attack() override;
	virtual void AttackWithDirection(float AttackAngleDegrees) override;
	

	// 이펙트 스폰용 타이머 핸들러
	FTimerHandle AttackEffectTimerHandle;

	// 이펙트 재생 딜레이 (초)
	UPROPERTY(EditDefaultsOnly, Category = VFX, meta = (ClampMin = "0", UIMin = "0"))
	float EffectDelay = 0.2f;

	// 공격 이펙트 (Niagara 시스템)
	UPROPERTY(EditDefaultsOnly, Category = VFX)
	UNiagaraSystem * MeleeAttackEffect;

protected:
	// 근접 공격 관련 파라미터를 재정의하여 3x3m 범위 적용
	virtual float GetMeleeAttackBoxCenterOffset() const override { return 150.f; } // 박스 중심을 150 유닛 전방으로 이동
	virtual FVector GetMeleeAttackBoxHalfExtent() const override { return FVector(150.f, 150.f, 150.f); } // 3x3m 박스 (반치수)

protected:
	// 스킬 영역 관련 파라미터 재정의 (반지름, 지속시간, 효과 타입)
	// 기본 영역 반지름 400 (즉, 지름 8m), 지속시간 6초, 효과 타입 "Freeze"
	virtual float GetSkillAreaRadius() const { return 400.f; }
	virtual float GetSkillAreaLifeTime() const { return 6.f; }
	virtual FName GetSkillAreaEffectType() const { return FName("Freeze"); }

};