// Fill out your copyright notice in the Description page of Project Settings.

#include "ActorProjectile/WTProjectileLinear.h"

void AWTProjectileLinear::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    FVector NewLocation = GetActorLocation() + (InitialVelocity * DeltaTime);
    SetActorLocation(NewLocation);

    CheckMovedDistance();
}