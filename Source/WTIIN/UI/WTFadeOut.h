// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTFadeOut.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FFadeOutFinishedDelegate);

/**
 * 
 */
UCLASS()
class WTIIN_API UWTFadeOut : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

	
private:
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* FadeOutAnimation;
	
	UFUNCTION()
	void OnFadeOutAnimationFinished();

public:
	UPROPERTY()
	FFadeOutFinishedDelegate OnFadeOutFinished;

};
