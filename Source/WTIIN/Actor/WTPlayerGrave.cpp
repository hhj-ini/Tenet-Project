// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTPlayerGrave.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/WTCharacterNonPlayer.h"
#include "Components/WidgetComponent.h"
#include "Physics/WTCollision.h"

AWTPlayerGrave::AWTPlayerGrave()
{
    // BoxComponent를 생성하고 루트 컴포넌트로 설정
    BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
    RootComponent = BoxComponent;
    BoxComponent->SetBoxExtent(FVector(20.f, 20.f, 20.f)); // 필요에 따라 크기를 조정하세요.
    BoxComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    BoxComponent->SetHiddenInGame(true); // 디버그용으로 보이게 하려면 false로 설정
    BoxComponent->SetCollisionResponseToChannel(CCHANNEL_WTREDTEAMPAWNCHANNEL, ECR_Ignore);
    BoxComponent->SetCollisionResponseToChannel(CCHANNEL_WTBLUETEAMPAWNCHANNEL, ECR_Ignore);

    // Mesh 컴포넌트 생성 및 BoxComponent에 부착
    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/WTIIN/Model/Player/WTGrave.WTGrave'"));
    if (MeshAsset.Succeeded())
    {
        MeshComp->SetStaticMesh(MeshAsset.Object);
        MeshComp->SetRelativeLocation(FVector(0.f, 0.f, -20.f));
        MeshComp->SetRelativeRotation(FRotator(0.f, 90.f, 0.f)); // Yaw축 기준 90도 회전
    }

    UMaterialInterface* MaterialInstance = LoadObject<UMaterialInstance>(
        nullptr, TEXT("/Game/WTIIN/Model/Player/MI_Grave.MI_Grave")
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

void AWTPlayerGrave::BeginPlay()
{
    Super::BeginPlay();

    // 현재 위치에서 아래 방향으로 라인 트레이스를 수행하여 지면을 찾습니다.
    FVector StartLocation = GetActorLocation();
    FVector EndLocation = StartLocation - FVector(0.f, 0.f, 1000.f); // 충분히 낮은 곳까지 추적

    FHitResult HitResult;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);

    if (GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_Visibility, QueryParams))
    {

        FVector NewLocation = HitResult.ImpactPoint;
        NewLocation.Z += 20;
        SetActorLocation(NewLocation);
    }

    if (GetNetMode() != ENetMode::NM_ListenServer)
    {
        // 10초 후 자동 소멸
        SetLifeSpan(10.f); // 플레이어의 Respawn 타임과 동일, 일단 하드코딩
    }
}

void AWTPlayerGrave::Destroyed()
{
    OnExpired.Broadcast();
    Super::Destroyed();
}