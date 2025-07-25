// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTUserWidget.h"
#include "WTPracticeMode.generated.h"

class UButton;
/**
 * 
 */
UCLASS()
class WTIIN_API UWTPracticeMode : public UWTUserWidget
{
	GENERATED_BODY()	

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void OnSelectCharacterClicked();

	UFUNCTION()
	void OnExitButtonClicked();

// Change Level Section
public:
	virtual void OnFadeOutWidgetFinished() override;

	FName LevelPath;

private:
	UPROPERTY(meta = (BindWidget))
	UButton* SelectCharacterButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ExitButton;

public:
	void SetSelectCharacterButtonVisiblity(bool Mode);
};
