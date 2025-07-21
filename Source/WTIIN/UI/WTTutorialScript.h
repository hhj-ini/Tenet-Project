// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTEnum.h"
#include "Containers/Queue.h"
#include "WTTutorialScript.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTTutorialScript : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	void UpdateScript();
	void AddScript(ETutorialStatus Status);

private:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* ScriptText;

	UPROPERTY(meta = (BindWidget))
	class UButton* NextButton;

	UFUNCTION()
	void OnNextButtonClicked();

	UPROPERTY()
	TSubclassOf<class UWTInput> WTInputClass;

	TQueue<FString> ScriptQueue;

};
