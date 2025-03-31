// Fill out your copyright notice in the Description page of Project Settings.


#include "WTResurrectionSkillEffect.h"
#include "Actor/WTPlayerGrave.h"
#include "Character/WTCharacterBase.h"
#include "Engine/Engine.h"

void UWTResurrectionSkillEffect::ApplyEffect_Implementation(AActor* Target)
{
    if (!Target)
    {
        return;
    }

    // Target이 PlayerGrave 타입인지 확인합니다.
    AWTPlayerGrave* Grave = Cast<AWTPlayerGrave>(Target);
    if (Grave)
    {
        // Grave의 Owner는 죽은 캐릭터입니다.
        AWTCharacterBase* DeadCharacter = Cast<AWTCharacterBase>(Grave->GetOwner());
        if (DeadCharacter)
        {
            // 기존 부활(예: OnRespawnCircleExpired) 델리게이트 바인딩을 해제합니다.
            Grave->OnExpired.RemoveDynamic(DeadCharacter, &AWTCharacterBase::OnRespawnTimeExpired);
            // 시그 스킬 효과에 의해 즉시 부활을 실행합니다.
            DeadCharacter->InstantRespawn();
            UE_LOG(LogTemp, Log, TEXT("Sig Resurrection: InstantRespawn triggered for %s"), *DeadCharacter->GetName());
        }
    }
}