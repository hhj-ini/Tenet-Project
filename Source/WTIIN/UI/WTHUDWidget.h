// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameData/WTCharacterBaseStat.h"
#include "WTHUDWidget.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UWTHUDWidget(const FObjectInitializer& ObjectInitializer);

public:
	void UpdateStat(const FWTCharacterBaseStat& BaseStat, const FWTCharacterBaseStat& ModifierStat);
	void UpdateHpBar(float NewCurrentHp);
	void UpdateEnergyBar(float NewCurrentEnergy);
	void UpdateSkillCooldown(float RemainingTime);
	void SetSkillCooldownMax(float MaxCooldown);

protected:
	virtual void NativeConstruct() override;

protected:
	UPROPERTY()
	TObjectPtr<class UWTHpBarWidget> HpBar;

	UPROPERTY()
	TObjectPtr<class UWTEnergyBarWidget> EnergyBar;

	UPROPERTY()
	TObjectPtr<class UWTCharacterStatWidget> CharacterStat;

	UPROPERTY()
	TObjectPtr<class UWTSkillCooldownWidget> SkillCooldown;
	
};
