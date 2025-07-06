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
		SelectStatePortraitMap.Add(ECharSelectType::EnemyNotSelected, EnemyNotSelectedTexture);
	}

	UTexture2D* EnemySelectedTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_EnemySelected.C_EnemySelected"));
	if (EnemySelectedTexture)
	{
		SelectStatePortraitMap.Add(ECharSelectType::EnemySelected, EnemySelectedTexture);
	}

	UTexture2D* AllyNotSelectedTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_NotSelected.C_NotSelected"));
	if (AllyNotSelectedTexture)
	{
		SelectStatePortraitMap.Add(ECharSelectType::AllyNotSelected, AllyNotSelectedTexture);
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



	// 캐릭터 오버레이 Load
	UTexture2D* DescentOrigianlTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/descent_original.descent_original"));
	UTexture2D* DescentGrayTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayReady/descent_gray.descent_gray"));

	UTexture2D* RicoOrigianlTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/rico_original.rico_original"));
	UTexture2D* RicoGrayTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayReady/rico_gray.rico_gray"));

	UTexture2D* SigOrigianlTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/sig_original.sig_original"));
	UTexture2D* SigGrayTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayReady/sig_gray.sig_gray"));

	UTexture2D* MadOrigianlTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/mad_original.mad_original"));
	UTexture2D* MadGrayTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayReady/mad_gray.mad_gray"));

	UTexture2D* TabiOrigianlTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/tabi_original.tabi_original"));
	UTexture2D* TabiGrayTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayReady/tabi_gray.tabi_gray"));

	UTexture2D* SleyOrigianlTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/sley_original.sley_original"));
	UTexture2D* SleyGrayTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayReady/sley_gray.sley_gray"));

	UTexture2D* ForceOrigianlTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/force_original.force_original"));
	UTexture2D* ForceGrayTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayReady/force_gray.force_gray"));


	if (DescentOrigianlTexture && DescentGrayTexture)
	{
		FCharacterTextureSet DescentTextureSet;
		DescentTextureSet.UnselectetdTexture = DescentOrigianlTexture;
		DescentTextureSet.SelectedTexture = DescentGrayTexture;
		CharacterOverlayMap.Add(ECharacterType::Descent, DescentTextureSet);
	}
	
	if (RicoOrigianlTexture && RicoGrayTexture)
	{
		FCharacterTextureSet RicoTextureSet;
		RicoTextureSet.UnselectetdTexture = RicoOrigianlTexture;
		RicoTextureSet.SelectedTexture = RicoGrayTexture;
		CharacterOverlayMap.Add(ECharacterType::Rico, RicoTextureSet);
	}

	if (SigOrigianlTexture && SigGrayTexture)
	{
		FCharacterTextureSet SigTextureSet;
		SigTextureSet.UnselectetdTexture = SigOrigianlTexture;
		SigTextureSet.SelectedTexture = SigGrayTexture;
		CharacterOverlayMap.Add(ECharacterType::Sig, SigTextureSet);
	}

	if (MadOrigianlTexture && MadGrayTexture)
	{
		FCharacterTextureSet MadTextureSet;
		MadTextureSet.UnselectetdTexture = MadOrigianlTexture;
		MadTextureSet.SelectedTexture = MadGrayTexture;
		CharacterOverlayMap.Add(ECharacterType::Mad, MadTextureSet);
	}

	if (TabiOrigianlTexture && TabiGrayTexture)
	{
		FCharacterTextureSet TabiTextureSet;
		TabiTextureSet.UnselectetdTexture = TabiOrigianlTexture;
		TabiTextureSet.SelectedTexture = TabiGrayTexture;
		CharacterOverlayMap.Add(ECharacterType::Tabi, TabiTextureSet);
	}
	
	if (SleyOrigianlTexture && SleyGrayTexture)
	{
		FCharacterTextureSet SleyTextureSet;
		SleyTextureSet.UnselectetdTexture = SleyOrigianlTexture;
		SleyTextureSet.SelectedTexture = SleyGrayTexture;
		CharacterOverlayMap.Add(ECharacterType::Sley, SleyTextureSet);
	}

	if (ForceOrigianlTexture && ForceGrayTexture)
	{
		FCharacterTextureSet ForceTextureSet;
		ForceTextureSet.UnselectetdTexture = ForceOrigianlTexture;
		ForceTextureSet.SelectedTexture = ForceGrayTexture;
		CharacterOverlayMap.Add(ECharacterType::Force, ForceTextureSet);
	}

	UTexture2D* SelectedTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/SelectedImage.SelectedImage"));
	if (SelectedTexture)
	{
		SelectedOverlayImage = SelectedTexture;
	}

	UTexture2D* ReadyTexture = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/ReadyImage.ReadyImage"));
	if (ReadyTexture)
	{
		ReadyOverlayImage = ReadyTexture;
	}	

	// 팀 초상화를 모두 기본으로 변경
	AllyCharacter1->SetBrushFromTexture(AllyNotSelectedTexture);
	AllyCharacter2->SetBrushFromTexture(AllyNotSelectedTexture);
	AllyCharacter3->SetBrushFromTexture(AllyNotSelectedTexture);

	EnemyCharacter1->SetBrushFromTexture(EnemyNotSelectedTexture);
	EnemyCharacter2->SetBrushFromTexture(EnemyNotSelectedTexture);
	EnemyCharacter3->SetBrushFromTexture(EnemyNotSelectedTexture);

	CurrentButtonState = 0;
	SelectedCharacter = ECharacterType::None;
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
	switch (Index % 3)
	{
	case 0: TargetImage = AllyCharacter1; break;
	case 1: TargetImage = AllyCharacter2; break;
	case 2: TargetImage = AllyCharacter3; break;
	default: return;
	}

	if (TargetImage)
	{
		TargetImage->SetBrushFromTexture(*FoundPortrait);
	}
	ChangeButtonOverlayImage(Character, EButtonStatus::Ready);
}

void UWTSelectCharacter::ChangeEmemyCharacterImage(int Index)
{
	// 상대 팀이 선택 확정했을 경우 이미지 변경
	UTexture2D** SelectEnemy = SelectStatePortraitMap.Find(ECharSelectType::EnemySelected);
	if (!SelectEnemy || !(*SelectEnemy)) return;

	UImage* TargetImage = nullptr;
	switch (Index % 3)
	{
	case 0: TargetImage = EnemyCharacter1; break;
	case 1: TargetImage = EnemyCharacter2; break;
	case 2: TargetImage = EnemyCharacter3; break;
	default: return;
	}

	if (TargetImage)
	{
		TargetImage->SetBrushFromTexture(*SelectEnemy);
	}
}

void UWTSelectCharacter::UpdateTimerText(float InNewTime)
{
	if (InNewTime <= 0.1f)
	{
		TimerText->SetText(FText::FromString(TEXT("00:00")));
		this->SetVisibility(ESlateVisibility::HitTestInvisible);
		RemoveFromParent();
		if (OnSelectorRemovedDelegate.IsBound())
		{	// 델리게이트 호출로 Controller 에 selector 를 알림. 
			OnSelectorRemovedDelegate.Execute();
		}
		
		return;
	}

	int32 Seconds = FMath::Clamp(FMath::FloorToInt(InNewTime), 0, 59);
	FString TimerString = FString::Printf(TEXT("00:%02d"), Seconds);
	TimerText->SetText(FText::FromString(TimerString));

	UE_LOG(LogTemp, Warning, TEXT("RemainingTime: %.2f"), InNewTime);
}

void UWTSelectCharacter::ChangeButtonOverlayImage(ECharacterType Character, EButtonStatus Status)
{
	UImage* Image;

	switch (Character)
	{
	case ECharacterType::Descent:	Image = DescentOverlayImage; break;
	case ECharacterType::Rico:		Image = RicoOverlayImage; break;
	case ECharacterType::Mad:		Image = MadOverlayImage; break;
	case ECharacterType::Sley:		Image = SleyOverlayImage; break;
	case ECharacterType::Sig:		Image = SigOverlayImage; break;
	case ECharacterType::Tabi:		Image = TabiOverlayImage; break;
	case ECharacterType::Force:		Image = ForceOverlayImage; break;

	default: return;
	}

	if (Status == EButtonStatus::None)
	{
		//Image->SetVisibility(ESlateVisibility::Hidden);
		Image->SetVisibility(ESlateVisibility::HitTestInvisible);
		Image->SetBrushFromTexture(CharacterOverlayMap.Find(Character)->UnselectetdTexture);
		FWidgetTransform NewTransform;
		NewTransform.Scale.X = 1.5f;
		NewTransform.Scale.Y = 1.5f;
		NewTransform.Translation.Y = -33.0f;

		Image->SetRenderTransform(NewTransform);
	}
	else if (Status == EButtonStatus::Selected)
	{
		Image->SetVisibility(ESlateVisibility::Visible);
		Image->SetBrushFromTexture(CharacterOverlayMap.Find(Character)->UnselectetdTexture);
		FWidgetTransform NewTransform;
		NewTransform.Scale.X = 1.7f;
		NewTransform.Scale.Y = 1.7f;
		NewTransform.Translation.Y = -53.0f;
			
		Image->SetRenderTransform(NewTransform);
	}
	else if (Status == EButtonStatus::Ready)
	{
		Image->SetVisibility(ESlateVisibility::Visible);
		Image->SetBrushFromTexture(CharacterOverlayMap.Find(Character)->SelectedTexture);
	}
}

void UWTSelectCharacter::OnDescentButtonClicked()
{
	SelectedCharacter = ECharacterType::Descent;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnRicoButtonClicked()
{
	SelectedCharacter = ECharacterType::Rico;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnMadButtonClicked()
{
	SelectedCharacter = ECharacterType::Mad;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnSleyButtonClicked()
{
	SelectedCharacter = ECharacterType::Sley;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnSigButtonClicked()
{
	SelectedCharacter = ECharacterType::Sig;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnTabiButtonClicked()
{
	SelectedCharacter = ECharacterType::Tabi;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnForceButtonClicked()
{
	SelectedCharacter = ECharacterType::Force;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}
}

void UWTSelectCharacter::OnCompleteButtonClicked()
{
	if (SelectedCharacter == ECharacterType::None) return;
	this->SetVisibility(ESlateVisibility::HitTestInvisible);
	if (OnCharacterConfirmedDelegate.IsBound())
	{
		OnCharacterConfirmedDelegate.Execute();
	}
}

void UWTSelectCharacter::SetButtonState(uint8 InButtonState)
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s - %d"), Log_GetFuncName, InButtonState);

	AGameStateBase* GS = GetWorld()->GetGameState();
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
		return;
	}

	if (!CurrState)
	{	
		ChangeButtonOverlayImage(ChangeButton, EButtonStatus::None);
	}
	else
	{
		ChangeButtonOverlayImage(ChangeButton, EButtonStatus::Selected);
	}
	
}