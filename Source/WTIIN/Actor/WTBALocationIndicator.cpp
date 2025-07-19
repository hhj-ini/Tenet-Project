// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBALocationIndicator.h"


// Sets default values
AWTBALocationIndicator::AWTBALocationIndicator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	SetRootComponent(MeshComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMesh(TEXT("/Engine/BasicShapes/Plane"));
	if (PlaneMesh.Succeeded())
	{
		MeshComponent->SetStaticMesh(PlaneMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> IndicatorMat(TEXT("/Game/WTIIN/MaterialLibrary/M_BAIndicator.M_BAIndicator"));
	if (IndicatorMat.Succeeded())
	{
		MeshComponent->SetMaterial(0, IndicatorMat.Object);
	}

	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	MeshComponent->SetGenerateOverlapEvents(false);

	MeshComponent->SetRelativeLocation(FVector(0.f, 0.f, 0.5f));
}

// Called when the game starts or when spawned
void AWTBALocationIndicator::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWTBALocationIndicator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

