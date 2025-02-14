// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WTCharacterStatComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnHpZeroDelegate);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnHpChangedDelegate, float /*CurrentHp*/);

DECLARE_MULTICAST_DELEGATE(FOnMpZeroDelegate);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnMpChangedDelegate, float /*CurrentMp*/);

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

// Mp Section
	FOnMpZeroDelegate OnMpZero;
	FOnMpChangedDelegate OnMpChanged;

	FORCEINLINE float GetMaxMp() { return MaxMp; }
	FORCEINLINE float GetCurrentMp() { return CurrentMp; }
	float ConsumeMp(float MpCost);

protected:
	void SetMp(float NewMp);

	UPROPERTY(VisibleInstanceOnly, Category = Stat)
	float MaxMp;

	UPROPERTY(Transient, VisibleInstanceOnly, Category = Stat)
	float CurrentMp;
};
