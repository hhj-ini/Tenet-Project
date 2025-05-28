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
    OverlapComp->SetBoxExtent(FVector(25.f, 25.f, 50.f));
    OverlapComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    OverlapComp->SetCollisionResponseToAllChannels(ECR_Overlap);
    OverlapComp->SetGenerateOverlapEvents(true);
    OverlapComp->OnComponentBeginOverlap.AddDynamic(this, &AWTPortalIndicator::OnOverlapBegin);
    OverlapComp->OnComponentEndOverlap.AddDynamic(this, &AWTPortalIndicator::OnOverlapEnd);

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComp"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    MeshComp->SetMobility(EComponentMobility::Movable);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Game/WTIIN/Model/Player/Portal.Portal"));
    if (MeshAsset.Succeeded())
    {
        MeshComp->SetStaticMesh(MeshAsset.Object);
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MatAsset(
        TEXT("/Game/WTIIN/MaterialLibrary/MI_PortalIndicator.MI_PortalIndicator"));
    if (MatAsset.Succeeded())
    {
        MeshComp->SetMaterial(0, MatAsset.Object);
    }

    bIsOverlapping = false;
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
}

void AWTPortalIndicator::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
        bIsOverlapping = true;
        UpdateColor();
    }
}

void AWTPortalIndicator::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
    if (OtherActor && OtherActor != this)
    {
        bIsOverlapping = false;
        UpdateColor();
    }
}

void AWTPortalIndicator::UpdateColor()
{
    if (DynMaterial)
    {
        FLinearColor Color = bIsOverlapping ? FLinearColor::Red : FLinearColor::Green;
        DynMaterial->SetVectorParameterValue(TEXT("IndicatorColor"), Color);
    }
}

void AWTPortalIndicator::UpdateLocation(const FVector& DesiredLocation)
{
    FVector TraceStart = DesiredLocation + FVector(0.f, 0.f, 100.f);
    FVector TraceEnd = DesiredLocation - FVector(0.f, 0.f, 1000.f);
    FHitResult Hit;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this);
    if (GetWorld()->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, Params))
    {
        SetActorLocation(Hit.Location);
    }
    else
    {
        FVector Flat = DesiredLocation;
        Flat.Z = 0.f;
        SetActorLocation(Flat);
    }
}