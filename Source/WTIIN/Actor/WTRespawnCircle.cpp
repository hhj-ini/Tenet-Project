// Fill out your copyright notice in the Description page of Project Settings.


#include "WTRespawnCircle.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/WTCharacterNonPlayer.h"
#include "Components/WidgetComponent.h"

AWTRespawnCircle::AWTRespawnCircle()
{
    // BoxComponent를 생성하고 루트 컴포넌트로 설정
    BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
    RootComponent = BoxComponent;
    BoxComponent->SetBoxExtent(FVector(50.f, 50.f, 50.f)); // 필요에 따라 크기를 조정하세요.
    BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    BoxComponent->SetHiddenInGame(false); // 디버그용으로 보이게 하려면 false로 설정

    // Mesh 컴포넌트 생성 및 BoxComponent에 부착
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/WTIIN/Model/Player/WTGrave.WTGrave'"));
    if (MeshAsset.Succeeded())
    {
        MeshComp->SetStaticMesh(MeshAsset.Object);
        MeshComp->SetRelativeLocation(FVector(0.f, 0.f, 0.f));
        MeshComp->SetRelativeRotation(FRotator(0.f, 90.f, 0.f)); // Yaw축 기준 90도 회전
    }

    UMaterialInterface* MaterialInstance = LoadObject<UMaterialInstance>(
        nullptr, TEXT("/Game/WTIIN/Model/Player/MI_Grave.MI_Grave'")
    );

    if (MaterialInstance)
    {
        UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(MaterialInstance, this);
        if (DynMat)
        {
            MeshComp->SetMaterial(0, DynMat);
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

