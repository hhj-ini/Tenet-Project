// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerMelee.h"
#include "WTCharacterSley.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterSley : public AWTCharacterPlayerMelee
{
	GENERATED_BODY()

public:
	AWTCharacterSley();

protected:
	virtual void BeginPlay() override;
	virtual void MeleeAttackHitCheck() override;

	// Sley 돌진 스킬 구현
	virtual void ExecuteSkill() override;

	// 돌진 스킬의 거리와 지속 시간을 쉽게 수정할 수 있도록 UPROPERTY로 노출
	UPROPERTY(EditDefaultsOnly, Category = "Skill|Dash")
	float DashDistance;

	UPROPERTY(EditDefaultsOnly, Category = "Skill|Dash")
	float DashDuration;

	// 돌진 후 이동을 정지하기 위한 함수
	void StopDashing();
	
};
