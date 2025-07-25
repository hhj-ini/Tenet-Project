// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/WTUserWidget.h"
#include "WTMatchingWaitingWidget.generated.h"

class UImage;
class UTextBlock;

USTRUCT(BlueprintType)
struct FMapInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FString MapName;

	UPROPERTY()
	FString ImagePath;
};

/**
 * 
 */
UCLASS()
class WTIIN_API UWTMatchingWaitingWidget : public UWTUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;
	void OnMapDecide(const short InMapId);

	// Binding Section 
private:
	UPROPERTY(meta = (BindWidget))
	UImage* DecidedMapImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* DecidedMapText;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* DecidedMap;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* MatchingWaitAnim;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* MatchingBackground;

private:
	UPROPERTY()
	FTimerHandle DecidedAnimHandle;

	// Map Info 
private:
	UPROPERTY()
	TMap<int16, FMapInfo> MapInfoTable;
};
