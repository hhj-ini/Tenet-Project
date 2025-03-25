// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorSkill/WTSigAttackEffect.h"
#include "CharacterStat/WTCharacterStatComponent.h"

void UWTSigAttackEffect::ApplyEffect_Implementation(AActor* Target)
{
}

void UWTSigAttackEffect::TickEffect_Implementation(AActor* Target, float DeltaTime)
{
    if (Target)
    {
        float DamageThisFrame = 25.0f * DeltaTime; // 초당 25 데미지
        if (UWTCharacterStatComponent* StatComp = Target->FindComponentByClass<UWTCharacterStatComponent>())
        {
            StatComp->ApplyDamage(DamageThisFrame);
        }
    }
}

void UWTSigAttackEffect::RemoveEffect_Implementation(AActor* Target)
{
}
