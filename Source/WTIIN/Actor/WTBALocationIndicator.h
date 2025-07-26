// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WTBALocationIndicator.generated.h"

UCLASS()
class WTIIN_API AWTBALocationIndicator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWTBALocationIndicator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY()
	UStaticMeshComponent* MeshComponent;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void MappingSizeToBA(UGeometryCollectionComponent* TargetGC);

	UMaterialInterface* BlinkMaterial;

	void ChangeMaterialForTutorial();
};
