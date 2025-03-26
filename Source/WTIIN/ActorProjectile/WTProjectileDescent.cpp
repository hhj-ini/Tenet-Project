// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTProjectileDescent.h"
#include "Kismet/KismetMathLibrary.h"

AWTProjectileDescent::AWTProjectileDescent()
{
    
}

void AWTProjectileDescent::BeginPlay()
{
    Super::BeginPlay();
    InitialForwardVector = GetActorForwardVector();
    ProjectileSpeed = 300.f;

    InitialVelocity = FVector(InitialForwardVector.X, InitialForwardVector.Y, 0.f) * ProjectileSpeed;
    InitialLocation = GetActorLocation();

    CurrentVelocity = InitialVelocity;
}

void AWTProjectileDescent::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    ElapsedTime += DeltaTime;

    // 수평면에서 초기 방향에 따른 선형 이동 (Z축은 현재 위치 유지)
    FVector MoveDirection = CurrentVelocity * ElapsedTime;

    // 초기 방향에 대해 오른쪽 벡터를 구하여 곡선 오프셋 계산
    FVector SideDirection = FVector(-InitialForwardVector.Y, InitialForwardVector.X, 0.f).GetSafeNormal();
    FVector CurveOffset = SideDirection * (CurveAmplitude * FMath::Sin(CurveFrequency * ElapsedTime));

    FVector NewLocation = FVector(InitialLocation.X, InitialLocation.Y, GetActorLocation().Z) + MoveDirection + CurveOffset;

    FHitResult HitResult;
    SetActorLocation(NewLocation, true, &HitResult);
    if (HitResult.bBlockingHit)
    {
        OnHit(HitResult.Component.Get(), HitResult.GetActor(), HitResult.GetComponent(), FVector::ZeroVector, HitResult);
    }

    CheckMovedDistance();
}