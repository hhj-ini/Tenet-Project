// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTTimerWidget.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTTimerWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintImplementableEvent)
	void UpdateTimerText(const FText& NewTime);
};
