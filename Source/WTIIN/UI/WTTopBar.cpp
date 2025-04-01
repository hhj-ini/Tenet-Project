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

FText UWTTopBar::CreateTimerText(const float& seconds)
{
	//UE_LOG(LogTemp, Log, TEXT("%s - %f"), TEXT("CreateTimerText"), seconds);
	int32 Minutes = FMath::FloorToInt(seconds / 60);
	int32 Seconds = FMath::FloorToInt(seconds) % 60;
	FString Result = FString::Printf(TEXT("%d:%02d"), Minutes, Seconds);

	return FText::FromString(Result);
}

void UWTTopBar::SetTeamScore(uint8 RedTeamScoreNum, uint8 BlueTeamScoreNum)
{
	RedTeamScore->SetText(FText::FromString(FString::FromInt(RedTeamScoreNum)));
	BlueTeamScore->SetText(FText::FromString(FString::FromInt(BlueTeamScoreNum)));
}
