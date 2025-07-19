// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTMatchingWaitingWidget.generated.h"

class UImage;
class UTextBlock;

/**
 * 
 */
UCLASS()
class WTIIN_API UWTMatchingWaitingWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:


	// Binding Section 
private:
	UPROPERTY(meta = (BindWidget))
	UImage* DecidedMapImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DecidedMapText;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* DecidedMap;
};
