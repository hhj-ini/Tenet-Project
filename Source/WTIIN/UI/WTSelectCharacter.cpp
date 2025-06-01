// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSelectCharacter.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Game/WTPlayerState.h"
#include "GameFramework/GameStateBase.h"
#include "WTIIN.h"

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

	// 기본 초상화 이미지 Load
	UTexture2D* EnemyNotSelectedTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_EnemyNotSelected.C_EnemyNotSelected"));
	if (EnemyNotSelectedTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::EnemyNotSelected, EnemyNotSelectedTexture);
	}

	UTexture2D* EnemySelectedTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_EnemyNotSelected.C_EnemyNotSelected"));
	if (EnemySelectedTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::EnemySelected, EnemySelectedTexture);
	}

	UTexture2D* AllyNotSelectedTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_NotSelected.C_NotSelected"));
	if (AllyNotSelectedTexture)
	{
		CharacterPortraitMap.Add(ECharacterType::AllyNotSelected, AllyNotSelectedTexture);
	}

	// 캐릭터 초상화 Load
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

	// 팀 초상화를 모두 기본으로 변경
	AllyCharacter1->SetBrushFromTexture(AllyNotSelectedTexture);
	AllyCharacter2->SetBrushFromTexture(AllyNotSelectedTexture);
	AllyCharacter3->SetBrushFromTexture(AllyNotSelectedTexture);

	EnemyCharacter1->SetBrushFromTexture(EnemyNotSelectedTexture);
	EnemyCharacter2->SetBrushFromTexture(EnemyNotSelectedTexture);
	EnemyCharacter3->SetBrushFromTexture(EnemyNotSelectedTexture);

	CurrentButtonState = 0;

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
	// 아군 팀이 캐릭터 선택했을 때 초상화 변경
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

void UWTSelectCharacter::ChangeEmemyCharacterImage(int Index)
{
	// 상대 팀이 선택 확정했을 경우 이미지 변경
	UTexture2D** SelectEnemy = CharacterPortraitMap.Find(ECharacterType::EnemySelected);
	if (!SelectEnemy || !(*SelectEnemy)) return;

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
		TargetImage->SetBrushFromTexture(*SelectEnemy);
	}
}

void UWTSelectCharacter::SelectRandomCharacter()
{
	TArray<ECharacterType> SelectableCharacters = {
		ECharacterType::Descent,
		ECharacterType::Rico,
		ECharacterType::Mad,
		ECharacterType::Sley,
		ECharacterType::Sig,
		ECharacterType::Tabi,
		ECharacterType::Force
	};

	int32 Index = FMath::RandRange(0, SelectableCharacters.Num() - 1);
	// 중복 방지 처리 필요
	SelectedCharacter = SelectableCharacters[Index];
}

void UWTSelectCharacter::UpdateTimerText()
{
	if (RemainingTime <= 0.f)
	{
		GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
		TimerText->SetText(FText::FromString(TEXT("00:00")));
		if (SelectedCharacter == ECharacterType::AllyNotSelected)
		{
			SelectRandomCharacter();
		}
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
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnRicoButtonClicked()
{
	SelectedCharacter = ECharacterType::Rico;
	EnableAllButtons();
	RicoButton->SetIsEnabled(false);
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnMadButtonClicked()
{
	SelectedCharacter = ECharacterType::Mad;
	EnableAllButtons();
	MadButton->SetIsEnabled(false);
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnSleyButtonClicked()
{
	SelectedCharacter = ECharacterType::Sley;
	EnableAllButtons();
	SleyButton->SetIsEnabled(false);
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnSigButtonClicked()
{
	SelectedCharacter = ECharacterType::Sig;
	EnableAllButtons();
	SigButton->SetIsEnabled(false);
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnTabiButtonClicked()
{
	SelectedCharacter = ECharacterType::Tabi;
	EnableAllButtons();
	TabiButton->SetIsEnabled(false);
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnForceButtonClicked()
{
	SelectedCharacter = ECharacterType::Force;
	EnableAllButtons();
	ForceButton->SetIsEnabled(false);
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnCompleteButtonClicked()
{
	if (SelectedCharacter == ECharacterType::AllyNotSelected) return;
	this->SetVisibility(ESlateVisibility::HitTestInvisible);
	if (OnSelectorRemovedDelegate.IsBound())
	{	// 델리게이트 호출로 Controller 에 selector 를 알림. 
		OnSelectorRemovedDelegate.Execute();
	}
	RemoveFromParent();
}

void UWTSelectCharacter::SetButtonState(uint8 InButtonState)
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s - %d"), Log_GetFuncName, InButtonState);


	AGameStateBase* GM = GetWorld()->GetGameState();
	AWTPlayerState* MyWTPS = Cast<AWTPlayerState>(GetOwningPlayerState());

	uint8 PrevCurrDiff = CurrentButtonState ^ InButtonState;
	
	for (uint8 i = 0; i < 7; ++i)
	{	
		if (PrevCurrDiff & (1 << i))
		{
			ChangeButtonState(PrevCurrDiff & (1 << i));
		}
	}
	
	CurrentButtonState = InButtonState;
}

void UWTSelectCharacter::ChangeButtonState(uint8 InCharacterType)
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s - %d"), Log_GetFuncName, InCharacterType);
	ECharacterType ChangeButton = static_cast<ECharacterType>(InCharacterType);
	bool CurrState;

	switch (ChangeButton)
	{
	case ECharacterType::Descent:
		CurrState = DescentButton->GetIsEnabled();
		DescentButton->SetIsEnabled(!CurrState);
		break;

	case ECharacterType::Rico:
		CurrState = RicoButton->GetIsEnabled();
		RicoButton->SetIsEnabled(!CurrState);
		break;

	case ECharacterType::Mad:
		CurrState = MadButton->GetIsEnabled();
		MadButton->SetIsEnabled(!CurrState);
		break;

	case ECharacterType::Sley:
		CurrState = SleyButton->GetIsEnabled();
		SleyButton->SetIsEnabled(!CurrState);
		break;

	case ECharacterType::Sig:
		CurrState = SigButton->GetIsEnabled();
		SigButton->SetIsEnabled(!CurrState);
		break;

	case ECharacterType::Tabi:
		CurrState = TabiButton->GetIsEnabled();
		TabiButton->SetIsEnabled(!CurrState);
		break;

	case ECharacterType::Force:
		CurrState = ForceButton->GetIsEnabled();
		ForceButton->SetIsEnabled(!CurrState);
		break;

	default:
		break;
	}

}