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
	TSubclassOf<UUserWidget> TopBarWidgetClass;
	class UWTTopBar* TopBarWidget;

	FTimerHandle TimerHandle;
	float TotalTime = 0.f;

	void StartTimer();
	void UpdateTimer();
	void StopTimer();
	void ChangeTimerText();

	FText CreateTimerText(const float& seconds);

};
