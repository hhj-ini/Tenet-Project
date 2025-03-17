// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerMelee.h"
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
	
protected:
    // 2초 후에 실제 충돌체크를 수행하는 함수
    void PerformDelayedAttackHitCheck();

    // 공격 박스 계산에 사용할 캐싱된 전방 벡터와 회전
    FVector CachedAttackDirection;
    FRotator CachedAttackRotation;

    // 공격 범위 박스 중심의 오프셋 (전방 오프셋)
    virtual float GetMeleeAttackBoxCenterOffset() const override { return 350.f; }

    // 공격 범위 박스의 반치수 (가로 100cm, 세로 700cm( → 반치수: (50, 50, 350)))
    virtual FVector GetMeleeAttackBoxHalfExtent() const override { return FVector(350.f, 50.f, 50.f); }
};
