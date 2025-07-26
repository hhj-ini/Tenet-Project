// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTMatchingWaitingWidget.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"

void UWTMatchingWaitingWidget::NativeConstruct()
{
	{
		FMapInfo GrassGarden;
		GrassGarden.MapName = TEXT("풀숲 정원");
		GrassGarden.ImagePath = TEXT("/Game/WTIIN/UI/Resource/MapSnapshots/GrassGarden.GrassGarden");
		MapInfoTable.Add(1, GrassGarden);
	}

	{
		FMapInfo MineDesert;
		MineDesert.MapName = TEXT("폐광 사막");
		MineDesert.ImagePath = TEXT("/Game/WTIIN/UI/Resource/MapSnapshots/MineDesert.MineDesert");
		MapInfoTable.Add(2, MineDesert);
	}

	{
		FMapInfo TimeTown;
		TimeTown.MapName = TEXT("타임 타운");
		TimeTown.ImagePath = TEXT("/Game/WTIIN/UI/Resource/MapSnapshots/TimeTown.TimeTown");
		MapInfoTable.Add(3, TimeTown);
	}

	PlayAnimation(MatchingWaitAnim, 0.f, 0, EUMGSequencePlayMode::Forward, 1.f, false);
	PlayAnimation(MatchingBackground, 0.f, 0, EUMGSequencePlayMode::Forward, 1.f, false);
}

void UWTMatchingWaitingWidget::OnMapDecide(const short InMapId)
{
	FMapInfo DecidedMapInfo = *MapInfoTable.Find(InMapId);

	UTexture2D* MapInfoTexture = LoadObject<UTexture2D>(nullptr, *DecidedMapInfo.ImagePath);
	if (MapInfoTexture)
	{
		FSlateBrush Brush;
		Brush.SetResourceObject(MapInfoTexture);
		if (DecidedMapImage)
		{
			DecidedMapImage->SetBrush(Brush);
		}
	}

	if (DecidedMapText)
	{
		DecidedMapText->SetText(FText::FromString(DecidedMapInfo.MapName));
	}

	GetWorld()->GetTimerManager().SetTimer(DecidedAnimHandle, FTimerDelegate::CreateWeakLambda(this, [this] {
		PlayAnimation(DecidedMap);

		PlayMatchingCompleteSound();
		}), 2.0f, false);
	
}
