// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTPracticeMode.h"
#include "Kismet/GameplayStatics.h"
#include "UI/WTSelectCharacter.h"
#include "Components/Button.h"
#include "Player/WTPracticeController.h"

void UWTPracticeMode::NativeConstruct()
{
	Super::NativeConstruct();

	if (SelectCharacterButton) SelectCharacterButton->OnClicked.AddDynamic(this, &UWTPracticeMode::OnSelectCharacterClicked);
	if (ExitButton) ExitButton->OnClicked.AddDynamic(this, &UWTPracticeMode::OnExitButtonClicked);
}

void UWTPracticeMode::OnSelectCharacterClicked()
{
	PlayNextButtonSound();
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		AWTPracticeController* WTPC = Cast<AWTPracticeController>(PC);
		if (WTPC)
		{
			WTPC->AddSelectCharacterWidgetToViewport();
		}
	}
}

void UWTPracticeMode::OnExitButtonClicked()
{
	PlayNextButtonSound();
	LevelPath = FName(TEXT("/Game/WTIIN/Level/MainMenu/MainMenuLevel"));

	if (LevelPath.IsValid())
	{
		AddFadeOutWidgetToViewport();
	}

	ExitButton->SetIsEnabled(false);
}

void UWTPracticeMode::OnFadeOutWidgetFinished()
{
	if (LevelPath.IsValid())
	{
		if (UWorld* World = GetWorld())
		{
			UGameplayStatics::OpenLevel(World, LevelPath, true);
		}
		RemoveFromParent();
	}
}

void UWTPracticeMode::SetSelectCharacterButtonVisiblity(bool Mode)
{
	if (!Mode)
	{
		SelectCharacterButton->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		SelectCharacterButton->SetVisibility(ESlateVisibility::Visible);
	}
}
