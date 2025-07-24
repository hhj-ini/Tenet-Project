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

	UPROPERTY()
	TArray<TObjectPtr<UImage>> RedTeamImageArray;

// Blue team player image 

	UPROPERTY(meta = (BindWidget))
	UImage* BluePlayer1;
	UPROPERTY(meta = (BindWidget))
	UImage* BluePlayer2;
	UPROPERTY(meta = (BindWidget))
	UImage* BluePlayer3;

	UPROPERTY()
	TArray<TObjectPtr<UImage>> BlueTeamImageArray;

// Nickname Section
public:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* RedNickname1;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* RedNickname2;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* RedNickname3;

	UPROPERTY()
	TArray<TObjectPtr<UTextBlock>> RedNicknameArr;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* BlueNickname1;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* BlueNickname2;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* BlueNickname3;

	UPROPERTY()
	TArray<TObjectPtr<UTextBlock>> BlueNicknameArr;

public:
	void SetTeamScore(uint8 RedTeamScoreNum, uint8 BlueTeamScoreNum);

	void SetCharacterImage(const TMultiMap<uint8, TPair<ECharacterType, FString>> InCharTeamInfoMap);

// Anim Section
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* RedTeamNewScore;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* BlueTeamNewScore;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* GameOver;
};
