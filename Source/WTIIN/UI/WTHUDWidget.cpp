// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTHUDWidget.h"
#include "Interface/WTCharacterHUDInterface.h"
#include "WTHpBarWidget.h"
#include "WTEnergyBarWidget.h"
#include "WTCharacterStatWidget.h"
#include "UI/WTSkillCooldownWidget.h"

UWTHUDWidget::UWTHUDWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UWTHUDWidget::UpdateStat(const FWTCharacterBaseStat& BaseStat, const FWTCharacterBaseStat& ModifierStat)
{
	FWTCharacterBaseStat TotalStat = BaseStat + ModifierStat;
	HpBar->SetMaxHp(TotalStat.MaxHp);
	EnergyBar->SetMaxEnergy(TotalStat.MaxEnergy);

	CharacterStat->UpdateStat(BaseStat, ModifierStat);
}

void UWTHUDWidget::UpdateHpBar(float NewCurrentHp)
{
	HpBar->UpdateHpBar(NewCurrentHp);
}

void UWTHUDWidget::UpdateEnergyBar(float NewCurrentEnergy)
{
	EnergyBar->UpdateEnergyBar(NewCurrentEnergy);
}

void UWTHUDWidget::SetSkillCooldownMax(float MaxCooldown)
{
	if (SkillCooldown)
	{
		SkillCooldown->SetMaxCooldown(MaxCooldown);
	}
}

void UWTHUDWidget::UpdateSkillCooldown(float RemainingTime)
{
	if (SkillCooldown)
	{
		SkillCooldown->UpdateCooldown(RemainingTime);
	}
}

void UWTHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	HpBar = Cast<UWTHpBarWidget>(GetWidgetFromName(TEXT("WidgetHpBar")));
	ensure(HpBar);

	EnergyBar = Cast<UWTEnergyBarWidget>(GetWidgetFromName(TEXT("WidgetEnergyBar")));
	ensure(EnergyBar);

	CharacterStat = Cast<UWTCharacterStatWidget>(GetWidgetFromName(TEXT("WidgetCharacterStat")));
	ensure(CharacterStat);

	IWTCharacterHUDInterface* HUDPawn = Cast<IWTCharacterHUDInterface>(GetOwningPlayerPawn());
	if (HUDPawn)
	{
		HUDPawn->SetupHUDWidget(this);
	}

}
