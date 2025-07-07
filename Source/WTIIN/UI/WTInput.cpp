// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTInput.h"
#include "Components/EditableText.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "GameData/WTSaveInfo.h"

constexpr TCHAR* SaveSlotName = TEXT("WTLocalSave");
constexpr int32 SaveUserIndex = 0;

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

void UWTInput::OnButtonClicked()
{
	if (!PlayerNameText) return;

	const FString UserInput = PlayerNameText->GetText().ToString().TrimStartAndEnd();

	FString Warning = TEXT("");
	if (UserInput.IsEmpty() || UserInput.Len() < 4)
	{
		Warning = TEXT("닉네임은 2글자 이상이어야 합니다.");
		WarningText->SetText(FText::FromString(Warning));
		return;
	}
	else if (UserInput.Len() > 12)
	{
		Warning = TEXT("닉네임은 6글자 이하여야 합니다.");
		WarningText->SetText(FText::FromString(Warning));
		return;
	}

	UWTSaveInfo* SaveGame = Cast<UWTSaveInfo>(UGameplayStatics::CreateSaveGameObject(UWTSaveInfo::StaticClass()));
	SaveGame->PlayerName = UserInput;
	bool bSuccess = UGameplayStatics::SaveGameToSlot(SaveGame, SaveSlotName, SaveUserIndex);
	if (bSuccess)
	{
		UE_LOG(LogTemp, Warning, TEXT("User Name Saved: %s"), *UserInput);
		RemoveFromParent();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to Save User Name"));
	}
}
