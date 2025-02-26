// Fill out your copyright notice in the Description page of Project Settings.


#include "WTRespawnCircle.h"
#include "Components/SphereComponent.h"

AWTRespawnCircle::AWTRespawnCircle()
{

    SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
    RootComponent = SphereComponent;
    SphereComponent->InitSphereRadius(50.f);
    SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    UStaticMeshComponent* MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (MeshAsset.Succeeded())
    {
        MeshComp->SetStaticMesh(MeshAsset.Object);
        MeshComp->SetRelativeLocation(FVector(0.f, 0.f, 10.f));
        MeshComp->SetRelativeScale3D(FVector(0.5f));
    }
}

void AWTRespawnCircle::BeginPlay()
{
    Super::BeginPlay();
    // 10초 후 자동 소멸
    SetLifeSpan(5.f);
}

void AWTRespawnCircle::Destroyed()
{
    Super::Destroyed();
    OnExpired.Broadcast();
}

