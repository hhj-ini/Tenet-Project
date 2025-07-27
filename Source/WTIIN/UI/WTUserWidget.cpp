// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTUserWidget.h"
#include "Player/WTSoundController.h"
#include "Blueprint/UserWidget.h"
#include "UI/WTFadeOut.h"

void UWTUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	FadeOutWidgetClass = StaticLoadClass(UWTFadeOut::StaticClass(), nullptr, TEXT("/Game/WTIIN/UI/WBP_FadeOut.WBP_FadeOut_C"));
}

void UWTUserWidget::AddFadeOutWidgetToViewport()
{
	if (FadeOutWidgetClass)
	{
		FadeOutWidget = CreateWidget<UWTFadeOut>(GetWorld(), FadeOutWidgetClass);
		if (FadeOutWidget)
		{
			FadeOutWidget->AddToViewport();
			FadeOutWidget->OnFadeOutFinished.AddDynamic(this, &UWTUserWidget::OnFadeOutWidgetFinished);
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid FadeOutWidgetClass"));
	}
}

void UWTUserWidget::OnFadeOutWidgetFinished()
{
	// Override 해서 사용
	UE_LOG(LogTemp, Warning, TEXT("UWTUserWidget::OnFadeOutWidgetFinished"));
}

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

void UWTUserWidget::PlayGameOverSound()
{
	if (AWTSoundController* WTPC = GetWTPC())
	{
		if (WTPC->IsLocalController())
		{
			WTPC->PlayGameOverSound();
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
