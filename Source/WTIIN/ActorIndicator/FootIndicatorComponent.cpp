// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorIndicator/FootIndicatorComponent.h"



UFootIndicatorComponent::UFootIndicatorComponent()
{

	PrimaryComponentTick.bCanEverTick = true;
    HeightOffset = 1.f;
    //SetIsReplicated(true);

    IndicatorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FootIndicatorMesh"));
    IndicatorMesh->SetupAttachment(this);
    IndicatorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    IndicatorMesh->SetCastShadow(false);
    IndicatorMesh->SetRelativeLocation(FVector(0, 0, HeightOffset));
    IndicatorMesh->SetVisibility(true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMeshObj(TEXT("/Engine/BasicShapes/Plane"));
    if (PlaneMeshObj.Succeeded())
    {
        IndicatorMesh->SetStaticMesh(PlaneMeshObj.Object);
    }

    // 머터리얼 추가 필요
}

void UFootIndicatorComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UFootIndicatorComponent::SetIndicatorVisibility(bool isVisible)
{
    if (IndicatorMesh)
    {
        IndicatorMesh->SetVisibility(isVisible);
    }
}

