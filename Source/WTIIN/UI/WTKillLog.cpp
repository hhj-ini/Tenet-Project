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
}

void UWTKillLog::SetKillTeam(bool Team)
{
	if (!KillLogImage) return;

	// Blue Team
	if (Team)
	{
		UTexture2D* BlueTeamImage = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/BlueKillLogImage.BlueKillLogImage"));
		if (BlueTeamImage)
		{
			KillLogImage->SetBrushFromTexture(BlueTeamImage);
		}
	}
	// Red Team
	else
	{
		UTexture2D* RedTeamImage = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/RedKillLogImage.RedKillLogImage"));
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
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Descent.C_Descent");
		break;
	case ECharacterType::Rico:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Rico.C_Rico");
		break;
	case ECharacterType::Mad:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Mad.C_Mad");
		break;
	case ECharacterType::Sley:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Sley.C_Sley");
		break;
	case ECharacterType::Sig:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Sig.C_Sig");
		break;
	case ECharacterType::Tabi:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Tabi.C_Tabi");
		break;
	case ECharacterType::Force:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Force.C_Force");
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
	else
	{
		PlayAnimation(FadeOut);
	}
	++CurrentSlot;
}

void UWTKillLog::OnKillLogFadeOutFinished()
{
	//this->RemoveFromParent();
	SetVisibility(ESlateVisibility::Collapsed);
	bIsPlaying = false;
	CurrentSlot = 0;
}

void UWTKillLog::OnKillLogMoveFinished()
{
	GetWorld()->GetTimerManager().SetTimer(RemoveTimerHandle, this, &UWTKillLog::PlayFadeOutAnimation, 2.f, false);
	SetVisibility(ESlateVisibility::Collapsed);
	bIsPlaying = false;
	CurrentSlot = 0;
}
