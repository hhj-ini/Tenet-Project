// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorSkill/WTProjectileSpeedSkillEffect.h"
#include "ActorProjectile/WTProjectile.h"

void AWTProjectileSpeedSkillEffect::ApplyEffect_Implementation(AActor* Target)
{
	UE_LOG(LogTemp, Warning, TEXT("Projectile Detected"));

	// °¨¼Ó
	if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
	{
		Projectile->CurrentVelocity = Projectile->CurrentVelocity * 0.7;
	}
}

void AWTProjectileSpeedSkillEffect::RemoveEffect_Implementation(AActor* Target)
{
	if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
	{
		Projectile->CurrentVelocity = Projectile->InitVelocity;
	}
}
