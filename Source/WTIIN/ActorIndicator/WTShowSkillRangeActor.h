// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WTShowSkillRangeActor.generated.h"

UCLASS()
class WTIIN_API AWTShowSkillRangeActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWTShowSkillRangeActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void InitSkillRange(float Range, float Radius);
	void ShowSkillRange();
	void HideSkillRange();
	void UpdateLocation();

	/** 드래그된 World 위치를 받아서 CircleDecalComponent를 이동시킵니다. */
	UFUNCTION()
	void SetIndicatorLocation(const FVector& NewLocation);

	float GetSkillRange();
	FVector GetMouseLocation();

private:
	UPROPERTY(VisibleAnywhere)
	USceneComponent* RootSceneComponent;

	UPROPERTY(VisibleAnywhere)
	class UDecalComponent* CircleDecalComponent;

	UPROPERTY(VisibleAnywhere)
	class UDecalComponent* RangeDecalComponent;

	float SkillRange;
	float SkillSize;

	bool bIsActivated = false;
	FVector MouseLocation;
};
