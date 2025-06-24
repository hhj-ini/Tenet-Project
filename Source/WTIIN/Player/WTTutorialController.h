// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "WTTutorialController.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTTutorialController : public APlayerController
{
	GENERATED_BODY()
	
	
public:
	AWTTutorialController();

	virtual void BeginPlay() override;

	UPROPERTY()
	class UWTTutorialScript* ScriptWidget;

private:
	UPROPERTY()
	TSubclassOf<class UWTTutorialScript> ScriptWidgetClass;

};
