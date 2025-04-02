// Fill out your copyright notice in the Description page of Project Settings.

#include "ActorProjectile/WTProjectileLinear.h"

AWTProjectileLinear::AWTProjectileLinear()
{
    InitialVelocity = GetActorForwardVector() * ProjectileSpeed;
}


void AWTProjectileLinear::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 만약 InitialVelocity가 아직 0이면, 기본값으로 설정
    if (InitialVelocity.IsNearlyZero())
    {
        InitialVelocity = GetActorForwardVector() * ProjectileSpeed;
    }

    InitialVelocity = GetActorForwardVector() * ProjectileSpeed;

    FVector NewLocation = GetActorLocation() + (InitialVelocity * DeltaTime);
    SetActorLocation(NewLocation, true);

    CheckMovedDistance();
}