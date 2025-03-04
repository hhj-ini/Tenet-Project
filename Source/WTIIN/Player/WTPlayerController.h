// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "WTPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AWTPlayerController();
	
protected:
	virtual void BeginPlay() override;



// HUD Section
protected:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTHUDWidget> WTHUDWidgetClass; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTHUDWidget> WTHUDWidget; 

// Timer section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTTopBar> WTTopBarWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTTopBar> WTTopBarWidget;

protected:
	void RefreshTimer();
	
public:
	void ChangeTimerText(float RemainingTime);

	FText CreateTimerText(const float& seconds);

	
};
