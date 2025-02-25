// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTHpBarWidget.h"
#include "Components/ProgressBar.h"
#include "Interface/WTCharacterWidgetInterface.h"

UWTHpBarWidget::UWTHpBarWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	MaxHp = -1.0f;
}

void UWTHpBarWidget::NativeConstruct()
{
	Super::NativeConstruct();

	HpProgressBar = Cast<UProgressBar>(GetWidgetFromName(TEXT("PbHpBar")));
	ensure(HpProgressBar);

	IWTCharacterWidgetInterface* CharacterWidget = Cast<IWTCharacterWidgetInterface>(OwningActor);
	if (CharacterWidget)
	{
		CharacterWidget->SetupCharacterWidget(this);
	}
}

void UWTHpBarWidget::UpdateHpBar(float NewCurrentHp) // Hp 새로 세팅
{
	ensure(MaxHp > 0.0f);
	if (HpProgressBar)
	{
		HpProgressBar->SetPercent(NewCurrentHp / MaxHp);
	}
}
