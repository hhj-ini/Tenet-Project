// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WTShowSkillRangeComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WTIIN_API UWTShowSkillRangeComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	UWTShowSkillRangeComponent();

protected:
	virtual void BeginPlay() override;

public:
	void InitSkillRange(float Range, float Radius);
	void ShowSkillRange();
	void HideSkillRange();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	FVector GetEffectLocation();

	UPROPERTY(EditAnywhere)
	UMaterialInterface* SkillRangeMaterial;

private:
	UPROPERTY()
	UStaticMeshComponent* MeshComponent;

	void SetLocation();

	float SkillRange;
	float SkillSize;

	bool bIsActivated = false;
	
	FVector EffectLocation;
};
