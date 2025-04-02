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
	void DestroyActor(FVector HitLocation);

	UFUNCTION(BlueprintCallable, Category = "Chaos Destruction")
	void RestoreActor();

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

private:
	UPROPERTY()
	class UGeometryCollection* OriginalGC;

	int32 HitNumber = 0;
	bool IsDestroyed = false;
};
