// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSelectCharacter.h"
#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Animation/WidgetAnimation.h"
#include "Game/WTPlayerState.h"
#include "GameFramework/GameStateBase.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "WTIIN.h"
#include "Player/WTPlayerController.h"

void UWTSelectCharacter::NativeConstruct()
{
	// 버튼 바인딩
	if (DescentButton)
	{
		DescentButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnDescentButtonClicked);
	}
	if (RicoButton) 
	{
		RicoButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnRicoButtonClicked);
	}
	if (MadButton)
	{
		MadButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnMadButtonClicked);
	}
	if (SleyButton)
	{
		SleyButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnSleyButtonClicked);
	}
	if (SigButton)
	{
		SigButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnSigButtonClicked);
	}
	if (TabiButton)
	{
		TabiButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnTabiButtonClicked);
	}
	if (ForceButton)
	{
		ForceButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnForceButtonClicked);
	}
	if (CompleteButton)
	{
		CompleteButton->OnClicked.AddDynamic(this, &UWTSelectCharacter::OnCompleteButtonClicked);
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

	CurrentButtonState = 0;
	SelectedCharacter = ECharacterType::None;
}

void UWTSelectCharacter::NativeDestruct()
{
	Super::NativeDestruct();

	if (OnSelectorRemovedDelegate.IsBoundToObject(this))
	{
		OnSelectorRemovedDelegate.Unbind();
	}

	if (OnCharacterChangedDelegate.IsBoundToObject(this))
	{
		OnCharacterChangedDelegate.Unbind();
	}

	if (OnCharacterConfirmedDelegate.IsBoundToObject(this))
	{
		OnCharacterConfirmedDelegate.Unbind();
	}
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
	if (ECharacterType::None == Character)
	{
		return;
	}

	// 아군 팀이 캐릭터 선택했을 때 초상화 변경
	if (!CharacterOverlayMap.Find(Character))
	{
		return;
	}

	UTexture2D* FoundPortrait = CharacterOverlayMap.Find(Character)->UnselectetdTexture;

	if (!FoundPortrait) return;

	UImage* TargetImage = nullptr;
	UWidgetAnimation* TargetAnimation = nullptr;
	switch (Index % 3)
	{
	case 0: 
		TargetImage = AllySelectedCharImg1;
		TargetAnimation = Ally1Selected;
		break;
	case 1: 
		TargetImage = AllySelectedCharImg2;
		TargetAnimation = Ally2Selected;
		break;
	case 2:
		TargetImage = AllySelectedCharImg3;
		TargetAnimation = Ally3Selected;
		break;
	default: return;
	}

	if (TargetImage)
	{
		TargetImage->SetBrushFromTexture(FoundPortrait);
	}

	if (TargetAnimation)
	{
		PlayAnimation(TargetAnimation);
	}

	PlayFixCharacterSound();
	ChangeButtonOverlayImage(Character, EButtonStatus::Ready);
}

void UWTSelectCharacter::ChangeEmemyCharacterImage(int Index)
{
	// 상대 팀이 선택 확정했을 경우 애니메이션 재생

	UWidgetAnimation* TargetAnimation = nullptr;
	switch (Index % 3)
	{
	case 0: 
		TargetAnimation = Enemy1Selected;
		break;
	case 1: 
		TargetAnimation = Enemy2Selected;
		break;
	case 2: 
		TargetAnimation = Enemy3Selected;
		break;
	default: return;
	}

	if (TargetAnimation)
	{
		PlayAnimation(TargetAnimation);
	}
}

void UWTSelectCharacter::UpdateTimerText(float InNewTime)
{
	if (InNewTime <= 0.1f)
	{
		FSlateApplication::Get().ReleaseAllPointerCapture();
		TimerText->SetText(FText::FromString(TEXT("00:00")));
		this->SetVisibility(ESlateVisibility::Hidden);
		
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

FReply UWTSelectCharacter::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	if (InGestureEvent.GetPointerIndex() != 0)
	{
		return FReply::Unhandled();
	}
	return FReply::Handled();
}

void UWTSelectCharacter::SetTopBarVisibility(ESlateVisibility InVisibility)
{
	AllySelectedCharImg1->SetVisibility(InVisibility);
	AllySelectedCharImg2->SetVisibility(InVisibility);
	AllySelectedCharImg3->SetVisibility(InVisibility);
	AllyCharacterBox->SetVisibility(InVisibility);
	EnemyCharacterBox->SetVisibility(InVisibility);
	TimerBorder->SetVisibility(InVisibility);
}

void UWTSelectCharacter::OnDescentButtonClicked()
{
	SelectedCharacter = ECharacterType::Descent;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}

	if (!Cast<AWTPlayerController>(GetOwningPlayer()))
	{
		EnableAllButtons();
		DescentButton->SetIsEnabled(false);
	}
}

void UWTSelectCharacter::OnRicoButtonClicked()
{
	SelectedCharacter = ECharacterType::Rico;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}

	if (!Cast<AWTPlayerController>(GetOwningPlayer()))
	{
		EnableAllButtons();
		RicoButton->SetIsEnabled(false);
	}
}

void UWTSelectCharacter::OnMadButtonClicked()
{
	SelectedCharacter = ECharacterType::Mad;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}

	if (!Cast<AWTPlayerController>(GetOwningPlayer()))
	{
		EnableAllButtons();
		MadButton->SetIsEnabled(false);
	}
}

void UWTSelectCharacter::OnSleyButtonClicked()
{
	SelectedCharacter = ECharacterType::Sley;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}

	if (!Cast<AWTPlayerController>(GetOwningPlayer()))
	{
		EnableAllButtons();
		SleyButton->SetIsEnabled(false);
	}
}

void UWTSelectCharacter::OnSigButtonClicked()
{
	SelectedCharacter = ECharacterType::Sig;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}

	if (!Cast<AWTPlayerController>(GetOwningPlayer()))
	{
		EnableAllButtons();
		SigButton->SetIsEnabled(false);
	}
}

void UWTSelectCharacter::OnTabiButtonClicked()
{
	SelectedCharacter = ECharacterType::Tabi;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}

	if (!Cast<AWTPlayerController>(GetOwningPlayer()))
	{
		EnableAllButtons();
		TabiButton->SetIsEnabled(false);
	}
}

void UWTSelectCharacter::OnForceButtonClicked()
{
	SelectedCharacter = ECharacterType::Force;
	if (OnCharacterChangedDelegate.IsBound())
	{
		OnCharacterChangedDelegate.Execute(SelectedCharacter);
	}

	if (!Cast<AWTPlayerController>(GetOwningPlayer()))
	{
		EnableAllButtons();
		ForceButton->SetIsEnabled(false);
	}
}

void UWTSelectCharacter::OnCompleteButtonClicked()
{
	if (AWTPlayerController* WTPC = Cast<AWTPlayerController>(GetOwningPlayer()))
	{	// 멀티플레이 중일 때
		if (AWTPlayerState* WTPS = Cast<AWTPlayerState>(GetOwningPlayerState()))
		{
			if (WTPS->Character == ECharacterType::None)
			{
				PlayAnimation(NoticeNotSelectChar);
				PlayAlreadySelectedSound();
				return;
			}
			this->SetVisibility(ESlateVisibility::HitTestInvisible);
			if (OnCharacterConfirmedDelegate.IsBound())
			{
				OnCharacterConfirmedDelegate.Execute();
			}
		}
	}
	else
	{	// 연습모드나 튜토리얼 모드일 때
		if (SelectedCharacter == ECharacterType::None) return;
		{
			this->SetVisibility(ESlateVisibility::HitTestInvisible);
			if (OnCharacterConfirmedDelegate.IsBound())
			{
				OnCharacterConfirmedDelegate.Execute();
			}
		}
	}
}

void UWTSelectCharacter::SetButtonState(uint8 InButtonState, FText InName)
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s - %d"), Log_GetFuncName, InButtonState);
	uint8 PrevCurrDiff = CurrentButtonState ^ InButtonState;
	
	for (uint8 i = 0; i < 7; ++i)
	{	
		if (PrevCurrDiff & (1 << i))
		{
			ChangeButtonState(PrevCurrDiff & (1 << i), InName);
		}
	}
	
	CurrentButtonState = InButtonState;
}

void UWTSelectCharacter::ChangeButtonState(uint8 InCharacterType, FText InName)
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s - %d"), Log_GetFuncName, InCharacterType);
	ECharacterType ChangeButton = static_cast<ECharacterType>(InCharacterType);
	UTextBlock* TargetText;
	bool CurrState;

	switch (ChangeButton)
	{
	case ECharacterType::Descent:
		CurrState = DescentButton->GetIsEnabled();
		DescentButton->SetIsEnabled(!CurrState);
		TargetText = DescentSeletorName;
		break;

	case ECharacterType::Rico:
		CurrState = RicoButton->GetIsEnabled();
		RicoButton->SetIsEnabled(!CurrState);
		TargetText = RicoSeletorName;
		break;

	case ECharacterType::Mad:
		CurrState = MadButton->GetIsEnabled();
		MadButton->SetIsEnabled(!CurrState);
		TargetText = MadSeletorName;
		break;

	case ECharacterType::Sley:
		CurrState = SleyButton->GetIsEnabled();
		SleyButton->SetIsEnabled(!CurrState);
		TargetText = SleySeletorName;
		break;

	case ECharacterType::Sig:
		CurrState = SigButton->GetIsEnabled();
		SigButton->SetIsEnabled(!CurrState);
		TargetText = SigSeletorName;
		break;

	case ECharacterType::Tabi:
		CurrState = TabiButton->GetIsEnabled();
		TabiButton->SetIsEnabled(!CurrState);
		TargetText = TabiSeletorName;
		break;

	case ECharacterType::Force:
		CurrState = ForceButton->GetIsEnabled();
		ForceButton->SetIsEnabled(!CurrState);
		TargetText = ForceSeletorName;
		break;

	default:
		return;
	}
	
	if (Cast<AWTPlayerController>(GetOwningPlayer()))
	{
		if (!CurrState)
		{
			ChangeButtonOverlayImage(ChangeButton, EButtonStatus::None);
			TargetText->SetVisibility(ESlateVisibility::Hidden);
		}
		else
		{
			ChangeButtonOverlayImage(ChangeButton, EButtonStatus::Selected);
			TargetText->SetText(InName);
			TargetText->SetVisibility(ESlateVisibility::HitTestInvisible);

		}
	}	
	PlaySelectCharacterSound();
}