// Fill out your copyright notice in the Description page of Project Settings.

#include "WTRegressionSkillEffect.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/Engine.h"

void UWTRegressionSkillEffect::ApplyEffect_Implementation(AActor* Target)
{
    if (UWTCharacterStatComponent* StatComp = Target->FindComponentByClass<UWTCharacterStatComponent>())
    {
        // 아직 효과가 적용되지 않은 대상인 경우 원래 스탯을 저장
        if (!OriginalStats.Contains(Target))
        {
            FWTCharacterBaseStat OriginalStat = StatComp->GetBaseStat();
            OriginalStats.Add(Target, OriginalStat);
        }

        // 저장해둔 원래 스탯을 가져와 현재 체력 비율 계산
        FWTCharacterBaseStat OriginalStat = OriginalStats[Target];
        float CurrentHp = StatComp->GetCurrentHp();
        float HpRatio = (OriginalStat.MaxHp > 0) ? CurrentHp / OriginalStat.MaxHp : 1.0f;

        // 각 스탯을 20% 감소 (0.8배)
        FWTCharacterBaseStat ModifiedStat = OriginalStat;
        ModifiedStat.MaxHp *= 0.8f;
        ModifiedStat.AttackDamage *= 0.8f;
        ModifiedStat.MovementSpeed *= 0.8f;
        ModifiedStat.AttackDelay *= 0.8f;

        // 수정된 스탯 적용
        StatComp->SetBaseStat(ModifiedStat);
        // 체력도 기존 비율에 맞춰 재계산 (최대 체력 초과 방지)
        StatComp->SetHp(FMath::Clamp(ModifiedStat.MaxHp * HpRatio, 0.0f, ModifiedStat.MaxHp));
    }
}

void UWTRegressionSkillEffect::RemoveEffect_Implementation(AActor* Target)
{
    if (UWTCharacterStatComponent* StatComp = Target->FindComponentByClass<UWTCharacterStatComponent>())
    {
        if (OriginalStats.Contains(Target))
        {
            FWTCharacterBaseStat OriginalStat = OriginalStats[Target];
            float ModifiedCurrentHp = StatComp->GetCurrentHp();
            // 0.8배로 감소시켰으므로, 원래 체력은 1/0.8배 (즉, 1.25배)로 복원
            float RestoredHp = ModifiedCurrentHp / 0.8f;
            RestoredHp = FMath::Clamp(RestoredHp, 0.0f, OriginalStat.MaxHp);

            // 원래 스탯과 체력으로 복원
            StatComp->SetBaseStat(OriginalStat);
            StatComp->SetHp(RestoredHp);

            // 복원 후 저장한 데이터를 제거
            OriginalStats.Remove(Target);
        }
    }
}