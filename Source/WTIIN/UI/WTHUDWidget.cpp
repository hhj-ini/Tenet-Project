// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTHUDWidget.h"
#include "Interface/WTCharacterHUDInterface.h"
#include "WTHpBarWidget.h"
#include "WTCharacterStatWidget.h"

UWTHUDWidget::UWTHUDWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UWTHUDWidget::UpdateStat(const FWTCharacterBaseStat& BaseStat, const FWTCharacterBaseStat& ModifierStat)
{
	FWTCharacterBaseStat TotalStat = BaseStat + ModifierStat;
	HpBar->SetMaxHp(TotalStat.MaxHp);

	CharacterStat->UpdateStat(BaseStat, ModifierStat);
}

void UWTHUDWidget::UpdateHpBar(float NewCurrentHp)
{
	HpBar->UpdateHpBar(NewCurrentHp);
}

void UWTHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	HpBar = Cast<UWTHpBarWidget>(GetWidgetFromName(TEXT("WidgetHpBar")));
	ensure(HpBar);

	CharacterStat = Cast<UWTCharacterStatWidget>(GetWidgetFromName(TEXT("WidgetCharacterStat")));
	ensure(CharacterStat);

	IWTCharacterHUDInterface* HUDPawn = Cast<IWTCharacterHUDInterface>(GetOwningPlayerPawn());
	if (HUDPawn)
	{
		HUDPawn->SetupHUDWidget(this);
	}

}
