// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "WTCharacterDescent.generated.h"

class USoundBase;
/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterDescent : public AWTCharacterPlayerRanged
{
	GENERATED_BODY()

public:
	AWTCharacterDescent();

public:
	// 스킬 영역 관련 파라미터 재정의 (반지름, 지속시간, 효과 타입)
	// 기본 영역 반지름 400 (즉, 지름 8m), 지속시간 6초, 효과 타입 "Freeze"
	virtual float GetSkillAreaRadius() const { return 350.f; }
	virtual float GetSkillAreaLifeTime() const { return 10.f; }
	virtual FName GetSkillAreaEffectType() const { return FName("ProjectileSpeed"); }
};
