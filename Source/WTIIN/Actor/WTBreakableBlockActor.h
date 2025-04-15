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
	UPROPERTY()
	class UGeometryCollection* OriginalGC;

	int32 HitNumber = 0;
	bool bIsDestroyed = false;

	UPROPERTY(EditAnywhere, Category = "Geometry Collection")
	TObjectPtr<UGeometryCollection> GeometryAsset;

	UPROPERTY()
	TObjectPtr<UGeometryCollectionComponent> GCComponent;

	UPROPERTY()
	TObjectPtr<class AChaosCacheManager> CacheManager;

	UPROPERTY()
	TObjectPtr<class UChaosCacheCollection> CacheCollection;

	static UGeometryCollectionComponent* TemplateGCComponent;

	float BeginTime;
	float MaxCacheTime;

	bool bIsRestoring = false;
	float CurrentRestoringTime;
};
