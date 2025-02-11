// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTWidgetComponent.h"
#include "WTUserWidget.h"

void UWTWidgetComponent::InitWidget()
{
	Super::InitWidget();

	UWTUserWidget* WTUserWidget = Cast<UWTUserWidget>(GetWidget());
	if (WTUserWidget)
	{
		WTUserWidget->SetOwningActor(GetOwner());
	}
}
