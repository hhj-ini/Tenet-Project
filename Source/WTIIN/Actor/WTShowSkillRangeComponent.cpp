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


	UMaterialInterface* DecalMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/WTIIN/MaterialLibrary/MI_Indicator"));
	if (DecalMaterial)
	{
		DecalComponent->SetDecalMaterial(DecalMaterial);
	}
}


// Called when the game starts
void UWTShowSkillRangeComponent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}

void UWTShowSkillRangeComponent::ShowSkillRange(float Range, float Radius)
{
}

void UWTShowSkillRangeComponent::HideSkillRange()
{
}
