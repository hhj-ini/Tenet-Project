// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerMelee.h"
#include "WTCharacterPlayerTabi.generated.h"

UCLASS()
class WTIIN_API AWTCharacterPlayerTabi : public AWTCharacterPlayerMelee
{
	GENERATED_BODY()

public:
	AWTCharacterPlayerTabi();

protected:
	virtual void BeginPlay() override;
	virtual void Attack() override;
	virtual void Skill() override;
	virtual void ExecuteSkill() override;

	// 근접 공격 관련 파라미터를 재정의하여 3x3m 범위 적용
	virtual float GetMeleeAttackBoxCenterOffset() const override { return 150.f; } // 박스 중심을 150 유닛 전방으로 이동
	virtual FVector GetMeleeAttackBoxHalfExtent() const override { return FVector(150.f, 150.f, 150.f); } // 3x3m 박스 (반치수)

};