// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorSkill/WTProjectileSpeedSkillEffect.h"
#include "ActorProjectile/WTProjectile.h"

void UWTProjectileSpeedSkillEffect::ApplyEffect_Implementation(AActor* Target)
{
	if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
	{
		Projectile->CurrentVelocity = Projectile->InitialVelocity * 0.7;
	}
}

void UWTProjectileSpeedSkillEffect::RemoveEffect_Implementation(AActor* Target)
{
	if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
	{
		Projectile->CurrentVelocity = Projectile->InitialVelocity;
	}
}

void UWTProjectileSpeedSkillEffect::TickEffect_Implementation(AActor* Target, float DeltaTime, AActor* SkillOwner)
{
	if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
	{
		UE_LOG(LogTemp, Warning, TEXT("TickEffect_Implementation - Projectile Detected"));
		Projectile->CurrentVelocity = Projectile->InitialVelocity * 0.1;
	}
}
