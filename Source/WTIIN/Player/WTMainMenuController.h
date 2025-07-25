// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTSoundController.h"
#include "WTMainMenuController.generated.h"


/**
 * 
 */
UCLASS()
class WTIIN_API AWTMainMenuController : public AWTSoundController
{
	GENERATED_BODY()
	
public:
	AWTMainMenuController();
	void CreateMatchingWidget();

protected:
	virtual void BeginPlay() override;
	
private:
	void ShowDecidedMapImage(const short InMapId);

// widget section
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TSubclassOf<class UWTMainMenu> WTMainMenuWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTMainMenu> WTMainMenuWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTMatchingWaitingWidget> WTMatchLoadingWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTMatchingWaitingWidget> WTMatchLoadingWidget;

	// Loading Widget Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTLoadingBeforeIngame> WTLoadingWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTLoadingBeforeIngame> WTLoadingWidget;
};
