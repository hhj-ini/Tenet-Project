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
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY()
	class UWTTutorialScript* ScriptWidget;

public:
	void ChangeStatus(ETutorialStatus Status);

	void TutorialEndWait();
private:
	UPROPERTY()
	TSubclassOf<class UWTTutorialScript> ScriptWidgetClass;

	FTimerHandle LoadingHandle;
	void OnLoadingFinished();

	void RotateCamera();
};
