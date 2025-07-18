// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Player/WTPlayerControllerBase.h"
#include "WTPracticeController.generated.h"

class UWTPracticeMode;
class UButton;
/**
 * 
 */
UCLASS()
class WTIIN_API AWTPracticeController : public AWTPlayerControllerBase
{
	GENERATED_BODY()
	
public:
	AWTPracticeController();

protected:
	virtual void BeginPlay() override;
	
protected:
	UPROPERTY()
	TSubclassOf<UWTPracticeMode> PracticeWidgetClass;

	UPROPERTY()
	UWTPracticeMode* PracticeWidget;

	UPROPERTY()
	TSubclassOf<class UWTSelectCharacter> SelectCharacterClass;

	UPROPERTY()
	UWTSelectCharacter* SelectCharacterWidget;

	void AddPracticeWidgetToViewport();
	void RotateCamera();

public:
	void AddSelectCharacterWidgetToViewport();
	
	UFUNCTION()
	void OnSelectWidgetConfirmed();
};
