// Fill out your copyright notice in the Description page of Project Settings.

#include "ActorProjectile/WTProjectileLinear.h"

AWTProjectileLinear::AWTProjectileLinear()
{
}

void AWTProjectileLinear::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 만약 InitialVelocity가 아직 0이면, 기본값으로 설정
    if (InitialVelocity.IsNearlyZero())
    {
        const float DefaultSpeed = 1000.0f;
        InitialVelocity = GetActorForwardVector() * DefaultSpeed;
    }

    FHitResult HitResult;
    FVector NewLocation = GetActorLocation() + (InitialVelocity * DeltaTime);
    SetActorLocation(NewLocation, true, &HitResult);

    if (HitResult.bBlockingHit)
    {
        OnHit(HitResult.Component.Get(), HitResult.GetActor(), HitResult.GetComponent(), FVector::ZeroVector, HitResult);
    }

    CheckMovedDistance();
}