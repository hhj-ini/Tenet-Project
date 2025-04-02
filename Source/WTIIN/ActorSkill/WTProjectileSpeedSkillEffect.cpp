// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorSkill/WTProjectileSpeedSkillEffect.h"
#include "ActorProjectile/WTProjectile.h"
#include "Engine/World.h"
#include "TimerManager.h"

void UWTProjectileSpeedSkillEffect::ApplyEffect_Implementation(AActor* Target)
{
	if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
	{
		// 효과가 처음 적용될 때 원래 ProjectileSpeed를 저장
		if (!OriginalProjectileSpeedMap.Contains(Target))
		{
			OriginalProjectileSpeedMap.Add(Target, Projectile->ProjectileSpeed);
		}
		// 원래 속도의 30%로 변경
		Projectile->ProjectileSpeed = OriginalProjectileSpeedMap[Target] * 0.3f;

		UE_LOG(LogTemp, Warning, TEXT("ApplyEffect called: Original Speed = %f, New Speed = %f"),
			OriginalProjectileSpeedMap.Contains(Target) ? OriginalProjectileSpeedMap[Target] : Projectile->ProjectileSpeed,
			Projectile->ProjectileSpeed);
	}
}

void UWTProjectileSpeedSkillEffect::RemoveEffect_Implementation(AActor* Target)
{
	if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
	{
		if (OriginalProjectileSpeedMap.Contains(Target))
		{
			if (UWorld* World = Target->GetWorld())
			{
				float Delay = LockDuration; // 필요에 따라 계산한 지연 시간
				FTimerHandle TimerHandle;
				World->GetTimerManager().SetTimer(TimerHandle, [this, Target]()
					{
						if (AWTProjectile* P = Cast<AWTProjectile>(Target))
						{
							P->ProjectileSpeed = OriginalProjectileSpeedMap[Target];
						}
						OriginalProjectileSpeedMap.Remove(Target);
					}, Delay, false);
			}
		}
	}
}

void UWTProjectileSpeedSkillEffect::TickEffect_Implementation(AActor* Target, float DeltaTime, AActor* SkillOwner)
{
	// 매 프레임 별 추가 작업이 필요 없다면 빈 구현으로 둡니다.
}
