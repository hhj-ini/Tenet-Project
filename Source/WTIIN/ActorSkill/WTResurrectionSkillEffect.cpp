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

    // Target이 PlayerGrave 타입인지 확인
    AWTPlayerGrave* Grave = Cast<AWTPlayerGrave>(Target);
    if (Grave)
    {
        // Grave의 Owner는 죽은 플레이어
        AWTCharacterBase* DeadCharacter = Cast<AWTCharacterBase>(Grave->GetOwner());
        if (DeadCharacter)
        {
            // 기본 부활 로직(예: OnRespawnTimeExpired)이 호출되지 않도록 기존 바인딩 제거
            Grave->OnExpired.RemoveDynamic(DeadCharacter, &AWTCharacterBase::OnRespawnTimeExpired);

            // Sig 스킬 효과에 의해 즉시 부활 실행
            DeadCharacter->InstantRespawn();

            // Grave를 즉시 제거하여, 나중에 OnExpired 이벤트가 발생되지 않도록 방지
            Grave->Destroy();

            UE_LOG(LogTemp, Log, TEXT("Sig Resurrection: InstantRespawn triggered for %s"), *DeadCharacter->GetName());
        }
    }
}