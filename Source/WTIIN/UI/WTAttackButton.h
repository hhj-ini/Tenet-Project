// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTAttackButton.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTAttackButton : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;

	UFUNCTION()
	void OnAttackButtonClicked();

public:
	UPROPERTY(meta = (BindWidget))
	class UButton* AttackButton;
};
