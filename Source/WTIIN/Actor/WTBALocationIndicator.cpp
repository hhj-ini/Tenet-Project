// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBALocationIndicator.h"
#include "GeometryCollection/GeometryCollectionComponent.h"

// Sets default values
AWTBALocationIndicator::AWTBALocationIndicator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(MeshComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> IndicatorMesh(TEXT("/Game/WTIIN/Model/BreakableBlock/SM_BAIndicator"));
	if (IndicatorMesh.Succeeded())
	{
		MeshComponent->SetStaticMesh(IndicatorMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> IndicatorMat(TEXT("/Game/WTIIN/MaterialLibrary/M_BlinkBAIndicator.M_BlinkBAIndicator"));
	if (IndicatorMat.Succeeded())
	{
		BlinkMaterial = IndicatorMat.Object;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("M_BAIndicator - Material Invalid"));
	}

	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MeshComponent->SetGenerateOverlapEvents(false);
}

// Called when the game starts or when spawned
void AWTBALocationIndicator::BeginPlay()
{
	Super::BeginPlay();
	
	// SetActorHiddenInGame(true);
}

void AWTBALocationIndicator::MappingSizeToBA(UGeometryCollectionComponent* TargetGC)
{
	if (!TargetGC || !MeshComponent) return;

	const FVector2D GCSize(TargetGC->Bounds.BoxExtent.X * 2.f, TargetGC->Bounds.BoxExtent.Y * 2.f);
	UE_LOG(LogTemp, Warning, TEXT("GCSize: %s"), *GCSize.ToString());

	const float PlaneBaseSize = 100.f;
	const FVector NewScale(GCSize.X / PlaneBaseSize, GCSize.Y / PlaneBaseSize, 1.f);
	UE_LOG(LogTemp, Warning, TEXT("NewScale: %s"), *NewScale.ToString());
	MeshComponent->SetWorldScale3D(NewScale);
}

void AWTBALocationIndicator::ChangeMaterialForTutorial()
{
	MeshComponent->SetMaterial(0, BlinkMaterial);
}

// Called every frame
void AWTBALocationIndicator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

