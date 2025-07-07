// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Components/UniformGridPanel.h"
#include "WTEnum.h"
#include "WTTopBar.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTTopBar : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TimerText;

	void SetTimerText(FText NewText);
	void SetTimerTextColor(FLinearColor NewColor);

	FText CreateTimerText(const float& seconds);

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* RedTeamScore;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* BlueTeamScore;

// Red team player image 

	UPROPERTY(meta = (BindWidget))
	UImage* RedPlayer1;
	UPROPERTY(meta = (BindWidget))
	UImage* RedPlayer2;
	UPROPERTY(meta = (BindWidget))
	UImage* RedPlayer3;

	UPROPERTY(meta = (BindWidget))
	UUniformGridPanel* RedTeamGridPanel;

// Blue team player image 

	UPROPERTY(meta = (BindWidget))
	UImage* BluePlayer1;
	UPROPERTY(meta = (BindWidget))
	UImage* BluePlayer2;
	UPROPERTY(meta = (BindWidget))
	UImage* BluePlayer3;

	UPROPERTY(meta = (BindWidget))
	UUniformGridPanel* BlueTeamGridPanel;

public:
	void SetTeamScore(uint8 RedTeamScoreNum, uint8 BlueTeamScoreNum);

	void SetCharacterImage(const TMultiMap<uint8, ECharacterType> InCharTeamInfoMap);

// Anim Section
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* RedTeamNewScore;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* BlueTeamNewScore;
};
