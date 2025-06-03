// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "LookDirectionIndicatorComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WTIIN_API ULookDirectionIndicatorComponent : public USceneComponent
{
	GENERATED_BODY()

public:	
	ULookDirectionIndicatorComponent();

    UFUNCTION()
    void UpdateColor(const FLinearColor& NewColor);

protected:
    virtual void OnRegister() override;
    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
    /** Mesh showing the look direction */
    UPROPERTY(EditDefaultsOnly, Category = "Indicator")
    UStaticMeshComponent* DirectionMesh;

    /** Optional material for the indicator */
    UPROPERTY(EditDefaultsOnly, Category = "Indicator")
    UMaterialInterface* IndicatorMaterial;

    UPROPERTY(EditDefaultsOnly, Category = "Indicator")
    float HeightOffset;

    UPROPERTY()
    UMaterialInstanceDynamic* DynamicMatInst = nullptr;
	
};
