// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTEnergyBarWidget.h"
#include "Components/ProgressBar.h"
#include "Interface/WTCharacterWidgetInterface.h"

UWTEnergyBarWidget::UWTEnergyBarWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	MaxEnergy = -1.0f;
}

void UWTEnergyBarWidget::NativeConstruct()
{
	Super::NativeConstruct();

	EnergyProgressBar = Cast<UProgressBar>(GetWidgetFromName(TEXT("PbEnergyBar")));
	ensure(EnergyProgressBar);

	IWTCharacterWidgetInterface* CharacterWidget = Cast<IWTCharacterWidgetInterface>(OwningActor);
	if (CharacterWidget)
	{
		CharacterWidget->SetupCharacterWidget(this);
	}
}

void UWTEnergyBarWidget::UpdateEnergyBar(float NewCurrentEnergy)
{
	ensure(MaxEnergy > 0.0f);
	if (EnergyProgressBar)
	{
		EnergyProgressBar->SetPercent(NewCurrentEnergy / MaxEnergy);
	}
}
