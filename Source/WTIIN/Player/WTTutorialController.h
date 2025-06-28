// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "WTEnum.h"
#include "WTPlayerControllerBase.h"
#include "WTTutorialController.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTTutorialController : public AWTPlayerControllerBase
{
	GENERATED_BODY()
	
	
public:
	AWTTutorialController();

	virtual void BeginPlay() override;

	UPROPERTY()
	class UWTTutorialScript* ScriptWidget;

public:
	void ChangeStatus(ETutorialStatus Status);

	UFUNCTION(Client, Reliable)
	void ClientChangeStatus(ETutorialStatus Status);
	void ClientChangeStatus_Implementation(ETutorialStatus Status);

private:
	UPROPERTY()
	TSubclassOf<class UWTTutorialScript> ScriptWidgetClass;

};
