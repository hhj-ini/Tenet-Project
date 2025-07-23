// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorSkill/WTSkillStatusEffect.h"
#include "WTSigAttackEffect.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTSigAttackEffect : public UWTSkillStatusEffect
{
	GENERATED_BODY()

public:
    UWTSigAttackEffect();

public:

    virtual void ApplyEffect_Implementation(AActor* Target) override;

    // 매 프레임 호출되어, 대상에게 DeltaTime에 비례하여 데미지를 줌 (초당 25 데미지)
    virtual void TickEffect_Implementation(AActor* Target, float DeltaTime, AActor* SkillOwner) override;

    virtual void RemoveEffect_Implementation(AActor* Target) override;
	
    virtual FName GetEffectType() const override { return FName("DoT"); }


//Sound Section
public:
    UPROPERTY()
    class USoundBase* DotDamageSound;

    void PlayDotDamageSound();
};
