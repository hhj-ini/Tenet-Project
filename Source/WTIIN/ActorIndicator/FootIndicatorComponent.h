// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "FootIndicatorComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WTIIN_API UFootIndicatorComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	UFootIndicatorComponent();

protected:
	virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

public:
    UPROPERTY(EditDefaultsOnly, Category = "Indicator")
    UStaticMeshComponent* IndicatorMesh;

    UPROPERTY(EditDefaultsOnly, Category = "Indicator")
    float HeightOffset;

    UPROPERTY(EditAnywhere, Category = "Rotation")
    float RotationSpeed = 7.0f;

    UFUNCTION(BlueprintCallable, Category = "Indicator")
    void SetIndicatorVisibility(bool isVisible);

private:
    float CurrentYaw = 0.f;
};
