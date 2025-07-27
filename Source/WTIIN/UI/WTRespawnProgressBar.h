// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTRespawnProgressBar.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTRespawnProgressBar : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;


protected:
	UPROPERTY(meta = (BindWidget))
	class UProgressBar* RespawnBar;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* Respawn;

	UFUNCTION()
	void OnRespawnAnimationEnded();
	
	
};
