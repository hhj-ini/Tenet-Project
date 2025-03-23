// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTShowSkillRangeActor.h"
#include "Components/DecalComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AWTShowSkillRangeActor::AWTShowSkillRangeActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	DecalComponent = CreateDefaultSubobject<UDecalComponent>(TEXT("Decal Component"));
	RootComponent = DecalComponent;
	DecalComponent->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
	DecalComponent->SetVisibility(false);
	DecalComponent->SetHiddenInGame(false);
	DecalComponent->DecalSize = FVector(50.f, 200.f, 200.f);

	static ConstructorHelpers::FObjectFinder<UMaterialInstance> DecalMaterial(TEXT("/Game/WTIIN/MaterialLibrary/MI_ShowSkillRangeDecal"));
	if (DecalMaterial.Succeeded())
	{
		DecalComponent->SetDecalMaterial(DecalMaterial.Object);
	}
}

// Called when the game starts or when spawned
void AWTShowSkillRangeActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWTShowSkillRangeActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWTShowSkillRangeActor::InitSkillRange(float Range, float Radius)
{
	SkillRange = Range;
	SkillSize = Radius;
	DecalComponent->DecalSize = FVector(50.f, SkillSize, SkillSize);
}

void AWTShowSkillRangeActor::ShowSkillRange()
{
	bIsActivated = true;
	DecalComponent->SetVisibility(true);
}

void AWTShowSkillRangeActor::HideSkillRange()
{
	bIsActivated = false;
	DecalComponent->SetVisibility(false);
}

void AWTShowSkillRangeActor::UpdateLocation(FVector NewLocation)
{
	DecalComponent->SetWorldLocation(NewLocation);

	// 디버그 구체로 디칼의 위치와 크기 확인
	DrawDebugSphere(GetWorld(), NewLocation, SkillSize, 12, FColor::Green, false, -1.0f);
	UE_LOG(LogTemp, Warning, TEXT("New Location: %s"), *NewLocation.ToString());
}

float AWTShowSkillRangeActor::GetSkillRange()
{
	return SkillRange;
}
