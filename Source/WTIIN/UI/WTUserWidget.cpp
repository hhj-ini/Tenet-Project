// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTUserWidget.h"
#include "Player/WTPlayerControllerBase.h"
#include "Player/WTMainMenuController.h"

void UWTUserWidget::PlayNextButtonSound()
{
	if (AWTPlayerControllerBase* WTPC = GetWTPC())
	{
		WTPC->PlayClickNextButtonSound();
	}
}

void UWTUserWidget::PlaySelectCharacterSound()
{
	if (AWTPlayerControllerBase* WTPC = GetWTPC())
	{
		WTPC->PlaySelectCharacterSound();
	}
}

void UWTUserWidget::PlayFixCharacterSound()
{
	if (AWTPlayerControllerBase* WTPC = GetWTPC())
	{
		WTPC->PlayFixCharacterSound();
	}
}

void UWTUserWidget::PlayAlreadySelectedSound()
{
	if (AWTPlayerControllerBase* WTPC = GetWTPC())
	{
		WTPC->PlayAlreadySelectedSound();
	}
}

void UWTUserWidget::PlaySelectLevelSound()
{
	if (AWTMainMenuController* MainMenuWTPC = GetMainMenuWTPC())
	{
		MainMenuWTPC->PlaySelectLevelSound();
	}
}

void UWTUserWidget::PlayMatchingCompleteSound()
{
	if (AWTMainMenuController* MainMenuWTPC = GetMainMenuWTPC())
	{
		MainMenuWTPC->PlayMatchingCompleteSound();
	}
}

AWTPlayerControllerBase* UWTUserWidget::GetWTPC()
{
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (AWTPlayerControllerBase* WTPC = Cast<AWTPlayerControllerBase>(PC))
		{
			return WTPC;
		}
	}

	return nullptr;
}

AWTMainMenuController* UWTUserWidget::GetMainMenuWTPC()
{
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (AWTMainMenuController* MainMenuWTPC = Cast<AWTMainMenuController>(PC))
		{
			return MainMenuWTPC;
		}
	}
	return nullptr;
}
