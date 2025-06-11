// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorSkill/WTFreezeSkillEffect.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Actor/WTBreakableBlockActor.h"
#include "ActorProjectile/WTProjectile.h"
#include "ActorProjectile/WTRicoSkillProjectile.h"
#include "Kismet/GameplayStatics.h"
#include "Player/WTPlayerController.h"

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

		if (AWTPlayerController* PC = Cast<AWTPlayerController>(Character->GetController()))
		{
			PC->SetAttackWidgetInput(false);
			PC->SetSkillWidgetInput(false);
			PC->SetMoveWidgetInput(false);
		}
	}
	else if (AWTBreakableBlockActor* Block = Cast<AWTBreakableBlockActor>(Target))
	{
		Block->SetFrozenStatus(true);
	}
	
	if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
	{
		if (!Target->IsA(AWTRicoSkillProjectile::StaticClass()))
		{
			Projectile->SetActorTickEnabled(false);
			Projectile->SetActorEnableCollision(false);
		}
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

		if (AWTPlayerController* PC = Cast<AWTPlayerController>(Character->GetController()))
		{
			PC->SetAttackWidgetInput(true);
			PC->SetSkillWidgetInput(true);
			PC->SetMoveWidgetInput(true);
		}
	}
	else if (AWTBreakableBlockActor* Block = Cast<AWTBreakableBlockActor>(Target))
	{
		Block->SetFrozenStatus(false);
	}

	if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
	{
		if (!Target->IsA(AWTRicoSkillProjectile::StaticClass()))
		{
			Projectile->Destroy();
		}
	}
}
