// Fill out your copyright notice in the Description page of Project Settings.

#include "ActorProjectile/WTProjectileLinear.h"

AWTProjectileLinear::AWTProjectileLinear()
{
    InitialVelocity = GetActorForwardVector() * ProjectileSpeed;
    CurrentVelocity = InitialVelocity;
}

void AWTProjectileLinear::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (InitialVelocity.IsNearlyZero())
    {
        InitialVelocity = GetActorForwardVector() * ProjectileSpeed;
        CurrentVelocity = InitialVelocity;
    }

    FHitResult HitResult;
    FVector NewLocation = GetActorLocation() + (CurrentVelocity * DeltaTime);
    SetActorLocation(NewLocation, true, &HitResult);

    if (HitResult.bBlockingHit)
    {
        OnHit(HitResult.Component.Get(), HitResult.GetActor(), HitResult.GetComponent(), FVector::ZeroVector, HitResult);
    }
    FVector NewLocation = GetActorLocation() + (InitialVelocity * DeltaTime);
    SetActorLocation(NewLocation, true);

    CheckMovedDistance();
}