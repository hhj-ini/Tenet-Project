// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OverlayBarWidget.generated.h"

class UWTHpBarWidget;
class UWTEnergyBarWidget;
class UTextBlock;

/**
 * 
 */
UCLASS()
class WTIIN_API UOverlayBarWidget : public UUserWidget
{
	GENERATED_BODY()
	
	
public:
	// WBP_OverlayBar의 CanvasPanel 아래에 놓은 WBP_HpBar, WBP_EnergyBar를 바인딩
	UPROPERTY(meta = (BindWidget))
	UWTHpBarWidget* HpBar;

	UPROPERTY(meta = (BindWidget))
	UWTEnergyBarWidget* EnergyBar;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* NickName;

	void SetNickname(FString InName);

	void SetNicknameVisibility(ESlateVisibility InVisibility);
	
};
