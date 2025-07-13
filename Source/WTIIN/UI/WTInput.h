// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTInput.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInputWidgetRemoved);
/**
 * 
 */
UCLASS()
class WTIIN_API UWTInput : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnButtonClicked();

public:
	UPROPERTY(meta = (BindWidget))
	class UEditableText* PlayerNameText;

	UPROPERTY(meta = (BindWidget))
	class UButton* CompleteButton;
	
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* WarningText;

	virtual void RemoveFromParent() override;

	UPROPERTY()
	FOnInputWidgetRemoved OnInputWidgetRemoved;
};
