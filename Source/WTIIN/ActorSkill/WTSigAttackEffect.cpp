// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorSkill/WTSigAttackEffect.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Kismet/GameplayStatics.h"

UWTSigAttackEffect::UWTSigAttackEffect()
{
    static ConstructorHelpers::FObjectFinder<USoundBase> DotDamageSoundRef(TEXT("/Game/WTIIN/Sound/Character/Sig/Sig_DotDmg.Sig_DotDmg"));
    if (DotDamageSoundRef.Succeeded())
    {
        DotDamageSound = DotDamageSoundRef.Object;
    }
}

void UWTSigAttackEffect::ApplyEffect_Implementation(AActor* Target)
{
}

void UWTSigAttackEffect::TickEffect_Implementation(AActor* Target, float DeltaTime, AActor* SkillOnwer)
{
    if (Target)
    {
        float DamageThisFrame = 25.0f * DeltaTime; // 초당 25 데미지
        APawn* SkillPawn = Cast<APawn>(SkillOnwer);
        AController* SkillOwnerController = SkillPawn->GetController();
        UGameplayStatics::ApplyDamage(Target, DamageThisFrame, SkillOwnerController, SkillOnwer, UDamageType::StaticClass());
    }
}

void UWTSigAttackEffect::RemoveEffect_Implementation(AActor* Target)
{
}

void UWTSigAttackEffect::PlayDotDamageSound()
{
    if (DotDamageSound)
    {
        UGameplayStatics::PlaySound2D(this, DotDamageSound);
    }
}
