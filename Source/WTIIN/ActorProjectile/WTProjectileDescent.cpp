// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTProjectileDescent.h"

void AWTProjectileDescent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ElapsedTime += DeltaTime;

	FVector MoveDirection = FVector(InitialForwardVector.X, InitialForwardVector.Y, 0) * (Velocity * ElapsedTime);
	FVector SideDirection = FVector(-InitialForwardVector.Y, InitialForwardVector.X, 0).GetSafeNormal();
	FVector CurveOffset = SideDirection * (CurveAmplitude * FMath::Sin(CurveFrequency * ElapsedTime));

	FVector NewLocation = FVector(InitialLocation.X, InitialLocation.Y, GetActorLocation().Z) + MoveDirection + CurveOffset;
	SetActorLocation(NewLocation);
}

void AWTProjectileDescent::BeginPlay()
{
	Super::BeginPlay();
	InitialForwardVector = GetActorForwardVector();
}
