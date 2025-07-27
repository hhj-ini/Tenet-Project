// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WTSkillRangeIndicator.generated.h"

UCLASS()
class WTIIN_API AWTSkillRangeIndicator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWTSkillRangeIndicator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void InitSkillRange(float Range, float Radius);
	void ShowSkillRange();
	void HideSkillRange();

	/** 드래그된 World 위치를 받아서 CircleDecalComponent를 이동시킵니다. */
	UFUNCTION()
	void SetIndicatorLocation(const FVector& NewLocation);

	float GetSkillRange();
	FVector GetMouseLocation();

private:
	UPROPERTY(VisibleAnywhere)
	USceneComponent* RootSceneComponent;

	UPROPERTY(VisibleAnywhere)
	class UStaticMeshComponent* CircleMeshComponent;

	UPROPERTY(VisibleAnywhere)
	class UStaticMeshComponent* RangeMeshComponent;

	float SkillRange;
	float SkillSize;

	bool bIsActivated = false;

	FVector MouseLocation;
	FVector DragOffset;
};
