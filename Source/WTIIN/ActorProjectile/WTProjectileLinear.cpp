// Fill out your copyright notice in the Description page of Project Settings.

#include "ActorProjectile/WTProjectileLinear.h"

AWTProjectileLinear::AWTProjectileLinear()
{
}

void AWTProjectileLinear::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    FHitResult HitResult;
    FVector NewLocation = GetActorLocation() + (InitialVelocity * DeltaTime);
    SetActorLocation(NewLocation, true, &HitResult);
    if (HitResult.bBlockingHit)
    {
        OnHit(HitResult.Component.Get(), HitResult.GetActor(), HitResult.GetComponent(), FVector::ZeroVector, HitResult);
    }
    CheckMovedDistance();
}