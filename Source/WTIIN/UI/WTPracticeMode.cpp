// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTPracticeMode.h"
#include "Kismet/GameplayStatics.h"
#include "UI/WTSelectCharacter.h"
#include "Components/Button.h"
#include "Player/WTPracticeController.h"

void UWTPracticeMode::NativeConstruct()
{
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
	UGameplayStatics::OpenLevel(GetWorld(), FName(TEXT("MainMenuLevel")), true);
}
