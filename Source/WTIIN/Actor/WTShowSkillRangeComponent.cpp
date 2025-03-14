// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTShowSkillRangeComponent.h"
#include "Components/DecalComponent.h"

// Sets default values for this component's properties
UWTShowSkillRangeComponent::UWTShowSkillRangeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	DecalComponent = CreateDefaultSubobject<UDecalComponent>(TEXT("Decal Component"));
	DecalComponent->SetupAttachment(this);
	DecalComponent->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
	DecalComponent->SetSortOrder(1);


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

void UWTShowSkillRangeComponent::InitSkillRange(float Range, float Radius)
{
	DecalComponent->DecalSize = FVector(Radius, Radius, 1.f);
	SkillRange = Range;
}

void UWTShowSkillRangeComponent::ShowSkillRange()
{
	bIsActivated = true;
	DecalComponent->SetVisibility(true);

	FVector DecalLocation = DecalComponent->GetComponentLocation();
	UE_LOG(LogTemp, Warning, TEXT("Decal Location: %s"), *DecalLocation.ToString());
}

void UWTShowSkillRangeComponent::HideSkillRange()
{
	bIsActivated = false;
	DecalComponent->SetVisibility(false);
}

void UWTShowSkillRangeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	if (bIsActivated)
	{
		SetLocation();
	}
}

void UWTShowSkillRangeComponent::SetLocation()
{
	APlayerController* PlayerController = Cast<APlayerController>(GetOwner());
	if (PlayerController)
	{
		FHitResult HitResult;

		if (PlayerController->GetHitResultUnderCursor(ECC_Visibility, false, HitResult))
		{
			DecalComponent->SetWorldLocation(HitResult.ImpactPoint);
		}
	}
	FVector DecalLocation = DecalComponent->GetComponentLocation();
	//UE_LOG(LogTemp, Warning, TEXT("Decal Location: %s"), *DecalLocation.ToString());
	FVector DecalSize = DecalComponent->DecalSize;

	// 디버그 구체로 디칼의 위치와 크기 확인
	DrawDebugSphere(GetWorld(), DecalLocation, DecalSize.X, 12, FColor::Green, false, -1.0f);
}
