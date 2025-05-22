// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSelectCharacter.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UWTSelectCharacter::NativeConstruct()
{
	// 버튼 바인딩
	if (DescentButton) DescentButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnDescentButtonClicked);
	if (RicoButton) RicoButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnRicoButtonClicked);
	if (MadButton) MadButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnMadButtonClicked);
	if (SleyButton) SleyButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnSleyButtonClicked);
	if (SigButton) SigButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnSigButtonClicked);
	if (TabiButton) TabiButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnTabiButtonClicked);
	if (ForceButton) ForceButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnForceButtonClicked);
	if (CompleteButton) CompleteButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnCompleteButtonClicked);

	// 캐릭터 초상화 Load
	UTexture2D* EnemyTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Enemy.C_Enemy"));
	if (EnemyTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::Enemy, EnemyTexture);
	}

	UTexture2D* DescentTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Descent.C_Descent"));
	if (DescentTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::Descent, DescentTexture);
	}

	UTexture2D* RicoTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Rico.C_Rico"));
	if (RicoTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::Rico, RicoTexture);
	}

	UTexture2D* MadTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Mad.C_Mad"));
	if (MadTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::Mad, MadTexture);
	}

	UTexture2D* SleyTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Sley.C_Sley"));
	if (SleyTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::Sley, SleyTexture);
	}

	UTexture2D* SigTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Sig.C_Sig"));
	if (SigTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::Sig, SigTexture);
	}

	UTexture2D* TabiTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Tabi.C_Tabi"));
	if (TabiTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::Tabi, TabiTexture);
	}

	UTexture2D* ForceTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Force.C_Force"));
	if (ForceTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::Force, ForceTexture);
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

void UWTSelectCharacter::ChangeEmemyCharacterImage(int Index, bool bReady)
{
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
	UE_LOG(LogTemp, Warning, TEXT("RemainingTime: %.2f"), RemainingTime);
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

void UWTSelectCharacter::OnCompleteButtonClicked()
{
	this->SetVisibility(ESlateVisibility::HitTestInvisible);
}