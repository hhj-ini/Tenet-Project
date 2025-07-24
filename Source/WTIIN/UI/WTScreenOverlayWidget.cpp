// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTScreenOverlayWidget.h"
#include "WTScreenOverlayWidget.h"
#include "Components/TextBlock.h"

void UWTScreenOverlayWidget::SetStateText(FText NewText)
{
	if (StateText)
	{
		StateText->SetText(NewText);
	}
}
