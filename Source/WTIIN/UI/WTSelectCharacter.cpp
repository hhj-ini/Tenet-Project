// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSelectCharacter.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UWTSelectCharacter::NativeConstruct()
{
	// 버튼 바인딩
	if (DescentButton) DescentButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnDescentButtonClicked);
	if (RicoButton) RicoButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnRicoButtonClicked);
	if (MadButton) MadButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnMadButtonClicked);
	if (SleyButton) SleyButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnSleyButtonClicked);
	if (SigButton) SigButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnSigButtonClicked);
	if (TabiButton) TabiButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnTabiButtonClicked);
	if (ForceButton) ForceButton->OnClicked.AddDynamic(this, UWTSelectCharacter::OnForceButtonClicked);

	// 캐릭터 초상화 Load
	ConstructorHelpers::FObjectFinder<UTexture2D> DescentAsset(TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Descent.C_Descent"));
	if (DescentAsset.Succeeded())
	{
		CharacterPortraitMap.Add(ECharacterType::Descent, DescentAsset.Object);
	}

	ConstructorHelpers::FObjectFinder<UTexture2D> RicoAsset(TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Rico.C_Rico"));
	if (RicoAsset.Succeeded())
	{
		CharacterPortraitMap.Add(ECharacterType::Rico, RicoAsset.Object);
	}

	ConstructorHelpers::FObjectFinder<UTexture2D> MadAsset(TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Mad.C_Mad"));
	if (MadAsset.Succeeded())
	{
		CharacterPortraitMap.Add(ECharacterType::Mad, MadAsset.Object);
	}

	ConstructorHelpers::FObjectFinder<UTexture2D> SleyAsset(TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Sley.C_Sley"));
	if (SleyAsset.Succeeded())
	{
		CharacterPortraitMap.Add(ECharacterType::Sley, SleyAsset.Object);
	}

	ConstructorHelpers::FObjectFinder<UTexture2D> SigAsset(TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Sig.C_Sig"));
	if (SigAsset.Succeeded())
	{
		CharacterPortraitMap.Add(ECharacterType::Sig, SigAsset.Object);
	}

	ConstructorHelpers::FObjectFinder<UTexture2D> TabiAsset(TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Tabi.C_Tabi"));
	if (TabiAsset.Succeeded())
	{
		CharacterPortraitMap.Add(ECharacterType::Tabi, TabiAsset.Object);
	}

	ConstructorHelpers::FObjectFinder<UTexture2D> ForceAsset(TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Force.C_Force"));
	if (ForceAsset.Succeeded())
	{
		CharacterPortraitMap.Add(ECharacterType::Force, ForceAsset.Object);
	}

	// 타이머 업데이트
	UpdateTimerText();

	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &UWTSelectCharacter::UpdateTimerText, 1.f, true);
}

void UWTSelectCharacter::EnableAllButtons()
{
	DescentButton->SetIsEnabled(true);
	RicoButton->SetIsEnabled(true);
	MadButton->SetIsEnabled(true);
	SleyButton->SetIsEnabled(true);
	SigButton->SetIsEnabled(true);
	TabiButton->SetIsEnabled(true);
	ForceButton->SetIsEnabled(true);
}

void UWTSelectCharacter::ChangeAllyCharacterImage(int Index, ECharacterType Character)
{
	UTexture2D** FoundPortrait = CharacterPortraitMap.Find(Character);
	if (!FoundPortrait || !(*FoundPortrait)) return;

	UImage* TargetImage = nullptr;
	switch (Index)
	{
	case 1: TargetImage = AllyCharacter1; break;
	case 2: TargetImage = AllyCharacter2; break;
	case 3: TargetImage = AllyCharacter3; break;
	default: return;
	}

	if (TargetImage)
	{
		TargetImage->SetBrushFromTexture(*FoundPortrait);
	}
}

void UWTSelectCharacter::UpdateTimerText()
{
	if (RemainingTime <= 0.f)
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
		TimerText->SetText(FText::FromString(TEXT("00:00")));
		return;
	}

	int32 Seconds = FMath::Clamp(FMath::FloorToInt(RemainingTime), 0, 59);
	FString TimerString = FString::Printf(TEXT("00:%02d"), Seconds);
	TimerText->SetText(FText::FromString(TimerString));

	RemainingTime -= 1.f;
}

void UWTSelectCharacter::OnDescentButtonClicked()
{
	SelectedCharacter = ECharacterType::Descent;
	EnableAllButtons();
	DescentButton->SetIsEnabled(false);
}

void UWTSelectCharacter::OnRicoButtonClicked()
{
	SelectedCharacter = ECharacterType::Rico;
	EnableAllButtons();
	RicoButton->SetIsEnabled(false);
}

void UWTSelectCharacter::OnMadButtonClicked()
{
	SelectedCharacter = ECharacterType::Mad;
	EnableAllButtons();
	MadButton->SetIsEnabled(false);
}

void UWTSelectCharacter::OnSleyButtonClicked()
{
	SelectedCharacter = ECharacterType::Sley;
	EnableAllButtons();
	SleyButton->SetIsEnabled(false);
}

void UWTSelectCharacter::OnSigButtonClicked()
{
	SelectedCharacter = ECharacterType::Sig;
	EnableAllButtons();
	SigButton->SetIsEnabled(false);
}

void UWTSelectCharacter::OnTabiButtonClicked()
{
	SelectedCharacter = ECharacterType::Tabi;
	EnableAllButtons();
	TabiButton->SetIsEnabled(false);
}

void UWTSelectCharacter::OnForceButtonClicked()
{
	SelectedCharacter = ECharacterType::Force;
	EnableAllButtons();
	ForceButton->SetIsEnabled(false);
}
