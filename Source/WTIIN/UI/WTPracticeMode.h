// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTPracticeMode.generated.h"

class UButton;
/**
 * 
 */
UCLASS()
class WTIIN_API UWTPracticeMode : public UUserWidget
{
	GENERATED_BODY()	

protected:
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void OnSelectCharacterClicked();

	UFUNCTION()
	void OnExitButtonClicked();



private:
	UPROPERTY(meta = (BindWidget))
	UButton* SelectCharacterButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ExitButton;
};
