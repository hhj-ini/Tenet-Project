// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTTopBar.h"

void UWTTopBar::SetTimerText(FText NewText)
{
	if (TimerText)
	{
		TimerText->SetText(NewText);
	}
}

void UWTTopBar::SetTimerTextColor(FLinearColor NewColor)
{
	if (TimerText)
	{
		TimerText->SetColorAndOpacity(FSlateColor(NewColor));
	}
}


