// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTProjectileDescent.h"
#include "Kismet/KismetMathLibrary.h"

AWTProjectileDescent::AWTProjectileDescent()
{
    ProjectileSpeed = 700.f;

    InitialForwardVector = FVector::ZeroVector;
}

void AWTProjectileDescent::BeginPlay()
{
    Super::BeginPlay();
    InitialForwardVector = GetActorForwardVector();

    InitialVelocity = FVector(InitialForwardVector.X, InitialForwardVector.Y, 0.f) * ProjectileSpeed;
    InitialLocation = GetActorLocation();
}

void AWTProjectileDescent::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 누적 시간에 따라 전방 이동 거리 계산 (cm 단위)
    ElapsedTime += DeltaTime;
    float ForwardDistance = ProjectileSpeed * ElapsedTime;

    // 8m(800cm)를 기준으로 정규화된 변수 u (0 ~ 1)
    float u = ForwardDistance / 800.0f;
    u = FMath::Clamp(u, 0.0f, 1.0f);

    // 초기 전방 벡터 방향으로 선형 이동
    FVector LinearOffset = InitialForwardVector * ForwardDistance;

    // 옆(측면) 이동 방향: 초기 전방 벡터에 수직인 오른쪽 방향
    FVector SideDirection = FVector(-InitialForwardVector.Y, InitialForwardVector.X, 0.f).GetSafeNormal();

    // S자 형태의 옆 오프셋 계산: sin(2πu)는 u=0과 1에서 0, u=0.25에서 최대, u=0.75에서 최소 값을 가짐
    float LateralFactor = FMath::Sin(2 * PI * u);
    FVector LateralOffset = SideDirection * (CurveAmplitude * LateralFactor);

    // 최종 위치: 초기 위치에 전방 이동과 옆 오프셋을 합산
    FVector NewLocation = InitialLocation + LinearOffset + LateralOffset;
    SetActorLocation(NewLocation, true);

    CheckMovedDistance();
}