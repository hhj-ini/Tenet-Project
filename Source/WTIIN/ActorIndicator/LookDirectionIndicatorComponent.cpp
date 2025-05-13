// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorIndicator/LookDirectionIndicatorComponent.h"


ULookDirectionIndicatorComponent::ULookDirectionIndicatorComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    //SetIsReplicated(true);

    DirectionMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DirectionMesh"));
    DirectionMesh->SetupAttachment(this);
    DirectionMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    DirectionMesh->SetCastShadow(false);
    DirectionMesh->SetRelativeLocation(FVector(100, 0, 50));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> TriangleMeshObj(TEXT("/Engine/BasicShapes/Plane"));
    if (TriangleMeshObj.Succeeded())
    {
        DirectionMesh->SetStaticMesh(TriangleMeshObj.Object);
    }
}

void ULookDirectionIndicatorComponent::OnRegister()
{
    Super::OnRegister();
    if (AActor* Owner = GetOwner())
    {
        AttachToComponent(Owner->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
    }
}

void ULookDirectionIndicatorComponent::BeginPlay()
{
    Super::BeginPlay();
    if (DirectionMesh && IndicatorMaterial)
    {
        DirectionMesh->SetMaterial(0, IndicatorMaterial);
    }
}

void ULookDirectionIndicatorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    if (AActor* Owner = GetOwner())
    {
        SetWorldRotation(Owner->GetActorRotation());
    }
}

