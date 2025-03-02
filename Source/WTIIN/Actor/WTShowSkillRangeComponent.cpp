// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTShowSkillRangeComponent.h"
#include "Components/DecalComponent.h"

// Sets default values for this component's properties
UWTShowSkillRangeComponent::UWTShowSkillRangeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	DecalComponent = CreateDefaultSubobject<UDecalComponent>(TEXT("Decal Component"));
	DecalComponent->SetupAttachment(this);
	DecalComponent->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
}


// Called when the game starts
void UWTShowSkillRangeComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UWTShowSkillRangeComponent::ShowIndicator(float Range, float Radius)
{
	DecalComponent->DecalSize = FVector(Range, Radius, 1.f);
	DecalComponent->SetVisibility(true);
}

void UWTShowSkillRangeComponent::HideIndicator()
{
	DecalComponent->SetVisibility(false);
}
