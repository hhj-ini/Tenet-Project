// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "WTCharacterSig.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterSig : public AWTCharacterPlayerRanged
{
	GENERATED_BODY()

public:
	AWTCharacterSig();

	virtual void AttackHitCheck() override;

private:
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerRPCSigAttack(FVector_NetQuantize IndicatorLocation);

protected:
	// 영역 반지름 150 (지름 3m), 지속시간 0.5초, 효과 타입 "Revive"
	virtual float GetSkillAreaRadius() const { return 150.f; }
	virtual float GetSkillAreaLifeTime() const { return 0.5f; }
	virtual FName GetSkillAreaEffectType() const { return FName("Resurrection"); }
};
