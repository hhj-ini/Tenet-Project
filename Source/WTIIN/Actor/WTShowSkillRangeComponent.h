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
	void ShowSkillRange();
	void HideSkillRange();
	void InitDecalComponent(float Radius, float Range);
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	bool bIsActivated = false;

private:
	void SetLocation();

	// Decal Component 사용하여 제작 계획이나 잠시 디버그 스피어로 대체
	UPROPERTY(VisibleAnywhere)
	class UDecalComponent* DecalComponent;

	float AttackRange;
};
