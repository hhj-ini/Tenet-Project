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

	
}

void UWTShowSkillRangeComponent::ShowSkillRange()
{
	SetLocation();
	DecalComponent->SetVisibility(true);

	FVector DecalLocation = DecalComponent->GetComponentLocation();
	UE_LOG(LogTemp, Warning, TEXT("Decal Location: %s"), *DecalLocation.ToString());
}

void UWTShowSkillRangeComponent::HideSkillRange()
{
	DecalComponent->SetVisibility(false);
<<<<<<< Updated upstream
	UE_LOG(LogTemp, Warning, TEXT("HideSkillRange"));
	FlushPersistentDebugLines(GetWorld());
<<<<<<< HEAD
}

void UWTShowSkillRangeComponent::InitDecalComponent(float Radius, float Range)
{
	// Decal Size 설정
	DecalComponent->DecalSize = FVector(5.f, Radius, 10.f);
	AttackRange = Range;
=======
>>>>>>> 7ead3d2059cc19df51b3aca53ac68275eee80807
=======
>>>>>>> Stashed changes
}

void UWTShowSkillRangeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	SetLocation();
}

void UWTShowSkillRangeComponent::SetLocation()
{
	APlayerController* PlayerController = Cast<APlayerController>(GetOwner());
	FVector HitResultLocation;

	if (PlayerController)
	{
		FHitResult HitResult;

		if (PlayerController->GetHitResultUnderCursor(ECC_Visibility, false, HitResult))
		{
			HitResultLocation = HitResult.ImpactPoint;
			DecalComponent->SetWorldLocation(HitResultLocation);
		}
	}
	FVector DecalSize = DecalComponent->DecalSize;

	// 사거리보다 멀리 있는 경우 사거리로 제한
	FVector DecalLocation = DecalComponent->GetComponentLocation();
	float PlayerToMouseDistance = (HitResultLocation - DecalLocation).Size();
	if (PlayerToMouseDistance > AttackRange)
	{
		DecalLocation = DecalLocation.GetSafeNormal() * AttackRange;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Decal Location: %s"), *DecalLocation.ToString());

	// 디버그 구체로 디칼의 위치와 크기 확인
	//DrawDebugSphere(GetWorld(), DecalLocation, DecalSize.X, 12, FColor::Green, false, 1.0f);
}
