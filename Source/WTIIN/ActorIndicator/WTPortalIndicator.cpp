// Fill out your copyright notice in the Description page of Project Settings.


#include "WTPortalIndicator.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"

AWTPortalIndicator::AWTPortalIndicator()
{
    PrimaryActorTick.bCanEverTick = true;

    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

    OverlapComp = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapComp"));
    OverlapComp->SetupAttachment(RootComponent);
    const FVector BoxExtent = FVector(25.f, 25.f, 80.f);
    OverlapComp->SetBoxExtent(BoxExtent);
    OverlapComp->SetRelativeLocation(FVector(0.f, 0.f, BoxExtent.Z));
    OverlapComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    OverlapComp->SetCollisionResponseToAllChannels(ECR_Overlap);
    OverlapComp->SetGenerateOverlapEvents(true); 
    OverlapComp->SetHiddenInGame(true);
    OverlapComp->OnComponentBeginOverlap.AddDynamic(this, &AWTPortalIndicator::OnOverlapBegin);
    OverlapComp->OnComponentEndOverlap.AddDynamic(this, &AWTPortalIndicator::OnOverlapEnd);

    OverlapComp->SetCollisionObjectType(ECC_GameTraceChannel9);

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    MeshComp->SetMobility(EComponentMobility::Movable);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/WTIIN/Model/Player/Portal.Portal"));
    if (MeshAsset.Succeeded())
    {
        MeshComp->SetStaticMesh(MeshAsset.Object);
        MeshComp->SetRelativeRotation(FRotator(0.f, 90.f, 0.f));
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MatAsset(
        TEXT("/Game/WTIIN/MaterialLibrary/MI_PortalIndicator.MI_PortalIndicator"));
    if (MatAsset.Succeeded())
    {
        MeshComp->SetMaterial(0, MatAsset.Object);
    }
    
    OverlapCount = 0;
}

void AWTPortalIndicator::BeginPlay()
{
    Super::BeginPlay();

    if (MeshComp)
    {
        DynMaterial = MeshComp->CreateDynamicMaterialInstance(0);
        if (DynMaterial)
        {
            UpdateColor();
        }
    }
}

void AWTPortalIndicator::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    AActor* OwnerActor = GetOwner();
    if (OwnerActor)
    {
        // 인디케이터와 플레이어의 Z 위치를 일치시켜야 평면 상에서만 회전
        FVector PlayerLoc = OwnerActor->GetActorLocation();
        FVector IndicatorLoc = GetActorLocation();
        PlayerLoc.Z = IndicatorLoc.Z;

        // 바라보는 회전 계산
        FRotator LookAtRot = (PlayerLoc - IndicatorLoc).Rotation();
        SetActorRotation(LookAtRot);
    }
}

void AWTPortalIndicator::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        ++OverlapCount;
        UpdateColor();
    }
}

void AWTPortalIndicator::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor && OtherActor != this)
    {
        --OverlapCount;
        if (OverlapCount < 0) OverlapCount = 0;  // 안전 장치
        UpdateColor();
    }
}

bool AWTPortalIndicator::IsPlacementValid() const
{
    // OverlapCount가 0 이면 겹친 액터가 없는 상태이므로, 설치 가능
    return (OverlapCount == 0);
}

void AWTPortalIndicator::UpdateColor()
{
    if (DynMaterial)
    {
        const bool bHasOverlap = (OverlapCount > 0);
        FLinearColor Color = bHasOverlap ? FLinearColor::Red : FLinearColor::Green;
        DynMaterial->SetVectorParameterValue(TEXT("BaseColor"), Color);
    }
}

void AWTPortalIndicator::UpdateLocation(const FVector& DesiredLocation)
{
    FVector Clamped = DesiredLocation;
    Clamped.Z = 1.f;                // Z는 항상 1로 고정
    SetActorLocation(Clamped);
}