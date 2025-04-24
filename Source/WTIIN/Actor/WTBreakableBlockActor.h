// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GeometryCollection/GeometryCollectionActor.h"
#include "WTBreakableBlockActor.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTBreakableBlockActor : public AGeometryCollectionActor
{
	GENERATED_BODY()

public:
	AWTBreakableBlockActor();

	UFUNCTION(BlueprintCallable, Category = "Chaos Destruction")
	void DestroyActor();

	UFUNCTION(BlueprintCallable, Category = "Chaos Destruction")
	void RestoreActor();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY(EditAnywhere, Category = "Geometry Collection")
	TObjectPtr<class UGeometryCollection> GeometryAsset;

	UPROPERTY()
	TObjectPtr<UGeometryCollectionComponent> GCComponent;

	bool bIsDestroyed = false;

	float BeginTime = 0.f;
};
