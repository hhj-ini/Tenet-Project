// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTUserWidget.h"
#include "WTEnergyBarWidget.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTEnergyBarWidget : public UWTUserWidget
{
	GENERATED_BODY()

public:
	UWTEnergyBarWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;

public:
	FORCEINLINE void SetMaxEnergy(float NewMaxEnergy) { MaxEnergy = NewMaxEnergy; }
	void UpdateEnergyBar(float NewCurrentEnergy);

protected:
	UPROPERTY()
	TObjectPtr<class UProgressBar> EnergyProgressBar;

	UPROPERTY()
	float MaxEnergy;
};