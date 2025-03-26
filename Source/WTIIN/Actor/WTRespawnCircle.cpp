// Fill out your copyright notice in the Description page of Project Settings.


#include "WTRespawnCircle.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/WTCharacterNonPlayer.h"
#include "Components/WidgetComponent.h"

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

    UMaterialInterface* MaterialInstance = LoadObject<UMaterialInstance>(
        nullptr, TEXT("/Game/WTIIN/MaterialLibrary/MI_SkillArea.MI_SkillArea")
    );

    if (MaterialInstance)
    {
        UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(MaterialInstance, this);
        if (DynMat)
        {
        
            DynMat->SetScalarParameterValue(FName("Opacity"), 3.0f);
            DynMat->SetVectorParameterValue(FName("Areacolor"), FLinearColor(1.0f, 0.5f, 0.0f, 1.0f));
            // 동적 머티리얼을 메쉬에 적용
            if (MeshComp)
            {
                MeshComp->SetMaterial(0, DynMat);
            }
        }
    }

    bReplicates = true;
}

void AWTRespawnCircle::BeginPlay()
{
    Super::BeginPlay();
    // 10초 후 자동 소멸
    SetLifeSpan(10.f); // 플레이어의 Respawn 타임과 동일, 일단 하드코딩
}

void AWTRespawnCircle::Destroyed()
{
    OnExpired.Broadcast();
    Super::Destroyed();
}

