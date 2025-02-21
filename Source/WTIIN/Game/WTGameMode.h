// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"

#include "WTGameMode.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AWTGameMode();
	
protected:
	void BeginPlay();

	// Timer section
	TSubclassOf<UUserWidget> TimerWidgetClass;
	UUserWidget* TimerWidget;

	FTimerHandle TimerHandle;
	float RemainedTime = 180.f;
	uint8 bIsTimerRunning : 1;

	UFUNCTION()
	void StartTimer();
	UFUNCTION()
	void UpdateTimer();
	UFUNCTION()
	void StopTimer();
	UFUNCTION()
	void ChangeTimerText();

	FText CreateTimerText(const float& seconds);
};
