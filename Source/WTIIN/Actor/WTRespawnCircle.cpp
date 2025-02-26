// Fill out your copyright notice in the Description page of Project Settings.


#include "WTRespawnCircle.h"
#include "Components/SphereComponent.h"

AWTRespawnCircle::AWTRespawnCircle()
{
    PrimaryActorTick.bCanEverTick = false;

    SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
    RootComponent = SphereComponent;
    SphereComponent->InitSphereRadius(100.f); // 원하는 반지름으로 조절
    SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision); // 충돌 비활성화
}

void AWTRespawnCircle::BeginPlay()
{
    Super::BeginPlay();
    // 10초 후 자동 소멸
    SetLifeSpan(10.f);
}

void AWTRespawnCircle::Destroyed()
{
    Super::Destroyed();
    OnExpired.Broadcast();
}

