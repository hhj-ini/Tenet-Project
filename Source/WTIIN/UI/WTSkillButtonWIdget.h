// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTSkillButtonWIdget.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTSkillButtonWIdget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeOnDragDetected(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent, UDragDropOperation*& OutOperation) override;

	UFUNCTION()
	void OnSkillButtonClicked();

public:
	UPROPERTY(meta = (BindWidget))
	class UButton* SkillButton;
};
