// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTShowSkillRangeComponent.h"
#include "Components/DecalComponent.h"

// Sets default values for this component's properties
UWTShowSkillRangeComponent::UWTShowSkillRangeComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>("Show Skill Range Mesh");
	MeshComponent->SetupAttachment(this);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MeshComponent->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
	MeshComponent->SetVisibility(false);
	MeshComponent->bHiddenInGame = false;
	MeshComponent->SetReceivesDecals(true);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMesh(TEXT("/Engine/BasicShapes/Plane"));
	if (PlaneMesh.Succeeded())
	{
		MeshComponent->SetStaticMesh(PlaneMesh.Object);
	}
	
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> ShowRangeMaterial(TEXT("/Game/WTIIN/MaterialLibrary/MI_ShowSkillRange"));
	if (ShowRangeMaterial.Succeeded())
	{
		SkillRangeMaterial = ShowRangeMaterial.Object;
		MeshComponent->SetMaterial(0, SkillRangeMaterial);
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
	SkillSize = Radius;
	SkillRange = Range;

	const float ScaleValue = Radius / 50.f;
	MeshComponent->SetWorldScale3D(FVector(ScaleValue, ScaleValue, 1.f));
}

void UWTShowSkillRangeComponent::ShowSkillRange()
{
	bIsActivated = true;
	MeshComponent->SetVisibility(true);
}

void UWTShowSkillRangeComponent::HideSkillRange()
{
	bIsActivated = false;
	MeshComponent->SetVisibility(false);
}

void UWTShowSkillRangeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	if (bIsActivated)
	{
		SetLocation();
	}
}

FVector UWTShowSkillRangeComponent::GetEffectLocation()
{
	return EffectLocation;
}

void UWTShowSkillRangeComponent::SetLocation()
{
	APlayerController* PlayerController = Cast<APlayerController>(GetOwner());
	if (PlayerController)
	{
		FHitResult HitResult;

		if (PlayerController->GetHitResultUnderCursor(ECC_Visibility, false, HitResult))
		{
			EffectLocation = HitResult.ImpactPoint;
		}
	}

	FVector CharacterLocation;
	APlayerController* PC = Cast<APlayerController>(GetOwner());
	if (PC) {
		APawn* ControlledPawn = PC->GetPawn();
		if (ControlledPawn)
		{
			CharacterLocation = ControlledPawn->GetActorLocation();
		}
	}
	FVector Direction = EffectLocation - CharacterLocation;

	if (Direction.Size() > SkillRange)
	{
		EffectLocation = CharacterLocation + Direction.GetSafeNormal() * SkillRange;
	}
	EffectLocation.Z = 0.f;

	// 디버그 구체로 디칼의 위치와 크기 확인
	DrawDebugSphere(GetWorld(), EffectLocation, SkillSize, 12, FColor::Green, false, -1.0f);

	MeshComponent->SetWorldLocation(EffectLocation);
}
