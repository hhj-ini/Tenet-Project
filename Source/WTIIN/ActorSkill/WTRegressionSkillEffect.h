// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorSkill/WTSkillStatusEffect.h"
#include "GameData/WTCharacterBaseStat.h"
#include "WTRegressionSkillEffect.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTRegressionSkillEffect : public UWTSkillStatusEffect
{
    GENERATED_BODY()

public:
    virtual void ApplyEffect_Implementation(AActor* Target) override;
    virtual void RemoveEffect_Implementation(AActor* Target) override;

    virtual FName GetEffectType() const override { return FName("Regression"); }

protected:
    // 각 대상의 원래 스탯을 저장하는 맵
    UPROPERTY()
    TMap<AActor*, FWTCharacterBaseStat> OriginalStats;
	
};
