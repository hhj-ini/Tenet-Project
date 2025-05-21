// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorSkill/WTFreezeSkillEffect.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Actor/WTBreakableBlockActor.h"

void UWTFreezeSkillEffect::ApplyEffect_Implementation(AActor* Target)
{
	if (ACharacter* Character = Cast<ACharacter>(Target))
	{
		if (Character->GetCharacterMovement())
		{
			// 이동을 정지시킵니다.
			Character->GetCharacterMovement()->DisableMovement();
			Character->GetCharacterMovement()->StopMovementImmediately();
		}
	}
	else if (AWTBreakableBlockActor* Block = Cast<AWTBreakableBlockActor>(Target))
	{
		Block->SetFrozenStatus(true);
	}
	
}

void UWTFreezeSkillEffect::RemoveEffect_Implementation(AActor* Target)
{
	if (ACharacter* Character = Cast<ACharacter>(Target))
	{
		if (Character->GetCharacterMovement())
		{
			// 기본적으로 MOVE_Walking 모드로 복원합니다.
			Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);
		}
	}
	else if (AWTBreakableBlockActor* Block = Cast<AWTBreakableBlockActor>(Target))
	{
		Block->SetFrozenStatus(false);
	}
}
