// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTUserWidget.h"
#include "Player/WTSoundController.h"

void UWTUserWidget::PlayNextButtonSound()
{
	if (AWTSoundController* WTPC = GetWTPC())
	{
		if (WTPC->IsLocalController())
		{
			WTPC->PlayClickNextButtonSound();
		}
	}
}

void UWTUserWidget::PlaySelectCharacterSound()
{
	if (AWTSoundController* WTPC = GetWTPC())
	{
		if (WTPC->IsLocalController())
		{
			WTPC->PlaySelectCharacterSound();
		}
	}
}

void UWTUserWidget::PlayFixCharacterSound()
{
	if (AWTSoundController* WTPC = GetWTPC())
	{
		if (WTPC->IsLocalController())
		{
			WTPC->PlayFixCharacterSound();
		}
	}
}

void UWTUserWidget::PlayAlreadySelectedSound()
{
	if (AWTSoundController* WTPC = GetWTPC())
	{
		if (WTPC->IsLocalController())
		{
			WTPC->PlayAlreadySelectedSound();
		}
	}
}

void UWTUserWidget::PlaySelectLevelSound()
{
	if (AWTSoundController* WTPC = GetWTPC())
	{
		if (WTPC->IsLocalController())
		{
			WTPC->PlaySelectLevelSound();
		}
	}
}

void UWTUserWidget::PlayMatchingCompleteSound()
{
	if (AWTSoundController* WTPC = GetWTPC())
	{
		if (WTPC->IsLocalController())
		{
			WTPC->PlayMatchingCompleteSound();
		}
	}
}

void UWTUserWidget::PlayNextScriptSound()
{
	if (AWTSoundController* WTPC = GetWTPC())
	{
		if (WTPC->IsLocalController())
		{
			WTPC->PlayNextScriptSound();
		}
	}
}

void UWTUserWidget::PlayKillLogSound()
{
	if (AWTSoundController* WTPC = GetWTPC())
	{
		if (WTPC->IsLocalController())
		{
			WTPC->PlayKillLogSound();
		}
	}
}

AWTSoundController* UWTUserWidget::GetWTPC()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		AWTSoundController* WTPC = Cast<AWTSoundController>(PC);
		if (WTPC)
		{
			return WTPC;
		}
	}
	return nullptr;
}
