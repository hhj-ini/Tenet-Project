// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WTCharacterStatComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnHpZeroDelegate);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnHpChangedDelegate, float /*CurrentHp*/);

DECLARE_MULTICAST_DELEGATE(FOnEnergyZeroDelegate);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnEnergyChangedDelegate, float /*CurrentEnergy*/);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WTIIN_API UWTCharacterStatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UWTCharacterStatComponent();

protected:
	virtual void BeginPlay() override;

// Hp Section
public:
	FOnHpZeroDelegate OnHpZero;
	FOnHpChangedDelegate OnHpChanged;

	FORCEINLINE float GetMaxHp() { return MaxHp; }
	FORCEINLINE float GetCurrentHp() { return CurrentHp; }
	float ApplyDamage(float InDamage);

protected:
	void SetHp(float NewHp);

	UPROPERTY(VisibleInstanceOnly, Category = Stat)
	float MaxHp;

	UPROPERTY(Transient, VisibleInstanceOnly, Category = Stat)
	float CurrentHp;

// Energy Section
public:
	FOnEnergyZeroDelegate OnEnergyZero;
	FOnEnergyChangedDelegate OnEnergyChanged;

	FORCEINLINE float GetMaxEnergy() { return MaxEnergy; }
	FORCEINLINE float GetCurrentEnergy() { return CurrentEnergy; }
	float ConsumeEnergy(float EnergyCost);

protected:
	void SetEnergy(float NewEnergy);

	UPROPERTY(VisibleInstanceOnly, Category = Stat)
	float MaxEnergy;

	UPROPERTY(Transient, VisibleInstanceOnly, Category = Stat)
	float CurrentEnergy;

	void RegenerateEnergy();
	FTimerHandle EnergyRecoveryTimerHandle;
};
