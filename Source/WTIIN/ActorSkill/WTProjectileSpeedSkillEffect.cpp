// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorSkill/WTProjectileSpeedSkillEffect.h"
#include "ActorSkill/WTSkillArea.h"
#include "Interface/WTPlayerStateInterface.h"
#include "ActorProjectile/WTProjectile.h"
#include "GameFramework/PlayerState.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Actor/WTBreakableBlockActor.h"

void UWTProjectileSpeedSkillEffect::BeginDestroy()
{
    // 안전하게 Outer → AActor → UWorld 순으로 널 체크
    if (UObject* Outer = GetOuter())
    {
        if (AActor* OuterActor = Cast<AActor>(Outer))
        {
            if (UWorld* World = OuterActor->GetWorld())
            {
                World->GetTimerManager().ClearAllTimersForObject(this);
            }
        }
    }
    Super::BeginDestroy();
}

void UWTProjectileSpeedSkillEffect::ApplyEffect_Implementation(AActor* Target)
{
    uint8 OwnerTeam = 0;

    if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
    {
        // 최초 적용 시 원래 속도를 Map에 저장
        if (!OriginalProjectileSpeedMap.Contains(Target))
        {
            OriginalProjectileSpeedMap.Add(Target, Projectile->ProjectileSpeed);
        }

        // 스킬 오너(시전자) 찾기
        AWTSkillArea* SkillArea = Cast<AWTSkillArea>(GetOuter());
        AActor* SkillOwner = SkillArea ? SkillArea->GetOwner() : nullptr;

        // 같은 팀이면 1.3배, 아니면 0.7배
        if (SkillOwner)
        {
            APawn* OwnerPawn = Cast<APawn>(SkillOwner);
            APawn* ProjectilePawn = Cast<APawn>(Projectile->GetOwner());
            if (OwnerPawn && ProjectilePawn)
            {
                if (IWTPlayerStateInterface* OwnerPS = Cast<IWTPlayerStateInterface>(OwnerPawn->GetPlayerState()))
                    if (IWTPlayerStateInterface* ProjPS = Cast<IWTPlayerStateInterface>(ProjectilePawn->GetPlayerState()))
                    {
                        if (OwnerPS->GetTeam() == ProjPS->GetTeam())
                        {
                            OwnerTeam = OwnerPS->GetTeam();
                            // 같은 팀: 30% 가속
                            Projectile->ProjectileSpeed = OriginalProjectileSpeedMap[Target] * 1.3f;
                        }
                        else
                        {
                            // 다른 팀: 30% 감속
                            Projectile->ProjectileSpeed = OriginalProjectileSpeedMap[Target] * 0.7f;
                        }

                        UE_LOG(LogTemp, Warning,
                            TEXT("ProjectileSpeedSkillEffect: Orig=%f, New=%f"),
                            OriginalProjectileSpeedMap[Target],
                            Projectile->ProjectileSpeed
                        );
                        return;
                    }
            }
        }
        // 혹시 Owner 정보가 없거나 캐스팅에 실패하면, 기본 감속 처리
        Projectile->ProjectileSpeed = OriginalProjectileSpeedMap[Target] * 0.7f;
    }
    if (AWTBreakableBlockActor* Block = Cast<AWTBreakableBlockActor>(Target))
    {
        Block->SetDescentTeam(OwnerTeam != 0);
        Block->SetSpeedStatus(true);
    }
}

void UWTProjectileSpeedSkillEffect::RemoveEffect_Implementation(AActor* Target)
{
    if (AWTProjectile* Projectile = Cast<AWTProjectile>(Target))
    {
        if (!OriginalProjectileSpeedMap.Contains(Target)) return;

        UWorld* World = Projectile->GetWorld();
        if (!World) return;

        // 타이머 델리게이트 바인딩
        FTimerDelegate TimerDel =
            FTimerDelegate::CreateUObject(
                this,
                &UWTProjectileSpeedSkillEffect::ResetProjectileSpeed_Internal,
                Target
            );

        FTimerHandle& Handle = ResetTimerHandles.FindOrAdd(Target);
        World->GetTimerManager().SetTimer(
            Handle,
            TimerDel,
            LockDuration,
            false
        );
    }
    else if (AWTBreakableBlockActor* Block = Cast<AWTBreakableBlockActor>(Target))
    {
        Block->SetSpeedStatus(false);
    }
}

void UWTProjectileSpeedSkillEffect::ResetProjectileSpeed_Internal(AActor* Target)
{
    if (AWTProjectile* P = Cast<AWTProjectile>(Target))
    {
        if (OriginalProjectileSpeedMap.Contains(P))
        {
            P->ProjectileSpeed = OriginalProjectileSpeedMap[P];
            OriginalProjectileSpeedMap.Remove(P);
        }
    }

    ResetTimerHandles.Remove(Target);
}


void UWTProjectileSpeedSkillEffect::TickEffect_Implementation(AActor* Target, float DeltaTime, AActor* SkillOwner)
{
	// 매 프레임 별 추가 작업이 필요 없다면 빈 구현으로 둡니다.
}
