// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTInput.h"
#include "Components/EditableText.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "GameData/WTSaveInfo.h"
#include "Game/WTTutorialGamemode.h"
#include "Player/WTTutorialController.h"
#include "Game/WTPlayerState.h"

void UWTInput::NativeConstruct()
{
	Super::NativeConstruct();

	if (CompleteButton)
	{
		CompleteButton->OnClicked.AddDynamic(this, &UWTInput::OnButtonClicked);
	}

	if (PlayerNameText)
	{
		PlayerNameText->SetKeyboardFocus();
	}
}

void UWTInput::NativeDestruct()
{
	OnInputWidgetRemoved.Broadcast();

	Super::NativeDestruct();
}

void UWTInput::OnButtonClicked()
{
	if (!PlayerNameText) return;

	PlayNextButtonSound();

	const FString UserInput = PlayerNameText->GetText().ToString().TrimStartAndEnd();

	FString Warning = TEXT("");
	if (UserInput.IsEmpty() || UserInput.Len() < 2)
	{
		Warning = TEXT("닉네임은 2글자 이상이어야 합니다.");
		WarningText->SetText(FText::FromString(Warning));
		return;
	}
	else if (UserInput.Len() > 6)
	{
		Warning = TEXT("닉네임은 6글자 이하여야 합니다.");
		WarningText->SetText(FText::FromString(Warning));
		return;
	}

	UWTSaveInfo* SaveGame = Cast<UWTSaveInfo>(UGameplayStatics::CreateSaveGameObject(UWTSaveInfo::StaticClass()));
	SaveGame->PlayerName = UserInput;

	bool bSuccess = UGameplayStatics::SaveGameToSlot(SaveGame, TEXT("WTLocalSave"), 0);

	if (bSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("User Name Saved: %s"), *UserInput);

		AGameModeBase* CurrentGameMode = GetWorld()->GetAuthGameMode();
		AWTTutorialGamemode* GM = Cast<AWTTutorialGamemode>(CurrentGameMode);
		if (GM)
		{
			GM->ChangeStatus(ETutorialStatus::MoveForward);

			AWTPlayerState* WTPS = Cast<AWTPlayerState>(GetOwningPlayerState());
			if (WTPS)
			{
				WTPS->SetPlayerName(UserInput);
			}
		}

		RemoveFromParent();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to Save User Name"));
	}
}