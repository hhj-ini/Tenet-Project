// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"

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
};
