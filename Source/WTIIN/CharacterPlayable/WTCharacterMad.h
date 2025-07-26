// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerMelee.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "WTCharacterMad.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterMad : public AWTCharacterPlayerMelee
{
	GENERATED_BODY()

public:
	AWTCharacterMad();

	virtual void AttackHitCheck() override;
    //virtual void ExecuteSkill() override;

    void SpawnAttackEffect();

    UPROPERTY()
    TArray<UNiagaraComponent*> AttackEffects;

    // 스킬 이펙트 (Niagara 시스템)
    UPROPERTY(EditDefaultsOnly, Category = VFX)
    UNiagaraSystem* SkillEffect;

    virtual void Attack() override;

protected:
    // 2초 후에 실제 충돌체크를 수행하는 함수
    void PerformDelayedAttackHitCheck();

    // 공격 박스 계산에 사용할 캐싱된 위치 데이터
    FVector CachedAttackDirection;
    FRotator CachedAttackRotation;
    FVector CachedAttackLocation;

    // 공격 범위 박스 중심의 오프셋 (전방 오프셋)
    virtual float GetMeleeAttackBoxCenterOffset() const override { return 350.f; }

    // 공격 범위 박스의 반치수 (가로 100cm, 세로 700cm( → 반치수: (50, 50, 350)))
    virtual FVector GetMeleeAttackBoxHalfExtent() const override { return FVector(350.f, 50.f, 50.f); }

protected:
    // 기본 영역 반지름 350 (즉, 지름 7m), 지속시간 10초, 효과 타입 "Regression"
    virtual float GetSkillAreaRadius() const { return 350.f; }
    virtual float GetSkillAreaLifeTime() const { return 10.f; }
    virtual FName GetSkillAreaEffectType() const { return FName("Regression"); }

public:
    virtual float GetAttackIndicatorStartOffset() const override
    {
        return GetCapsuleComponent()->GetScaledCapsuleRadius();
    }
};
