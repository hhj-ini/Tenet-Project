// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTKillLog.h"
#include "Animation/WidgetAnimation.h"
#include "Components/Image.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"

void UWTKillLog::NativeConstruct()
{
	// 애니메이션 끝났을 때 이벤트 바인딩
	if (FadeOut)
	{
		FWidgetAnimationDynamicEvent FadeOutFinishedEvent;
		FadeOutFinishedEvent.BindDynamic(this, &UWTKillLog::OnKillLogFadeOutFinished);

		BindToAnimationFinished(FadeOut, FadeOutFinishedEvent);
	}

	if (MoveToSlot1)
	{
		FWidgetAnimationDynamicEvent MoveFinishedEvent2;
		MoveFinishedEvent2.BindDynamic(this, &UWTKillLog::OnKillLogMoveFinished);

		BindToAnimationFinished(MoveToSlot1, MoveFinishedEvent2);
	}

	if (MoveToSlot2)
	{
		FWidgetAnimationDynamicEvent MoveFinishedEvent3;
		MoveFinishedEvent3.BindDynamic(this, &UWTKillLog::OnKillLogMoveFinished);

		BindToAnimationFinished(MoveToSlot2, MoveFinishedEvent3);
	}
	SetVisibility(ESlateVisibility::Collapsed);
	PlayKillLogSound();
}

void UWTKillLog::SetKillTeam(bool Team)
{
	if (!KillLogImage) return;

	// Blue Team
	if (Team)
	{
		UTexture2D* BlueTeamImage = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/KillLog/KillLog_a_blue_size.KillLog_a_blue_size"));
		if (BlueTeamImage)
		{
			KillLogImage->SetBrushFromTexture(BlueTeamImage);
		}
	}
	// Red Team
	else
	{
		UTexture2D* RedTeamImage = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/KillLog/KillLog_a_size_red.KillLog_a_size_red"));
		if (RedTeamImage)
		{
			KillLogImage->SetBrushFromTexture(RedTeamImage);
		}
	}
}

void UWTKillLog::SetKillCharacterImage(ECharacterType Character)
{
	if (!KillCharacter) return;

	KillCharacter->SetBrushFromTexture(LoadCharacterImage(Character));
}

void UWTKillLog::SetKilledCharacterImage(ECharacterType Character)
{
	if (!KilledCharacter) return;

	KilledCharacter->SetBrushFromTexture(LoadCharacterImage(Character));
}

void UWTKillLog::AddKillLog()
{
	this->SetVisibility(ESlateVisibility::HitTestInvisible);
	// 생성되자마자 Fade-in 애니메이션 실행
	if (FadeIn && RootPanel)
	{
		// RootPanel->SetRenderTranslation(FVector2D(0.f, 50.f));
		PlayAnimation(FadeIn);
	}
	bIsPlaying = true;
	PlayKillLogSound();
	// 2초 후 제거 타이머
	GetWorld()->GetTimerManager().SetTimer(RemoveTimerHandle, this, &UWTKillLog::PlayFadeOutAnimation, 2.f, false);
}

void UWTKillLog::PlayFadeOutAnimation()
{
	PlayAnimation(FadeOut);
}

UTexture2D* UWTKillLog::LoadCharacterImage(ECharacterType Character)
{
	FString Path;

	switch (Character)
	{
	case ECharacterType::Descent:
		Path = TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/descent_original.descent_original");
		break;
	case ECharacterType::Rico:
		Path = TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/rico_original.rico_original");
		break;
	case ECharacterType::Mad:
		Path = TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/mad_original.mad_original");
		break;
	case ECharacterType::Sley:
		Path = TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/Sley_Flip.Sley_Flip");
		break;
	case ECharacterType::Sig:
		Path = TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/sig_original.sig_original");
		break;
	case ECharacterType::Tabi:
		Path = TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/tabi_original.tabi_original");
		break;
	case ECharacterType::Force:
		Path = TEXT("/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/Force_Flip.Force_Flip");
		break;
	default: break;
	}

	if (Path.IsEmpty()) return nullptr;

	UTexture2D* LoadedTexture = LoadObject<UTexture2D>(nullptr, *Path);
	if (LoadedTexture)
	{
		return LoadedTexture;
	}

	return nullptr;
}

void UWTKillLog::MoveOneSlot()
{
	GetWorld()->GetTimerManager().ClearTimer(RemoveTimerHandle);

	if (CurrentSlot == 0)
	{
		PlayAnimation(MoveToSlot1);
	}
	else if (CurrentSlot == 1)
	{
		PlayAnimation(MoveToSlot2);
	}
	else if (CurrentSlot == 2)
	{
		PlayAnimation(FadeOut);
	}
	++CurrentSlot;
}

void UWTKillLog::OnKillLogFadeOutFinished()
{	// fade out 이후 호출
	SetVisibility(ESlateVisibility::Collapsed);
	bIsPlaying = false;
	CurrentSlot = 0;
}

void UWTKillLog::OnKillLogMoveFinished()
{	// move slot 이후 호출
	GetWorld()->GetTimerManager().SetTimer(RemoveTimerHandle, this, &UWTKillLog::PlayFadeOutAnimation, 2.f, false);
}
