// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/WTUserWidget.h"
#include "WTSkillCooldownWidget.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTSkillCooldownWidget : public UWTUserWidget
{
	GENERATED_BODY()
public:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable, Category = "Skill Cooldown")
	void SetMaxCooldown(float InMaxCooldown);

	UFUNCTION(BlueprintCallable, Category = "Skill Cooldown")
	void UpdateCooldown(float RemainingTime);

	UFUNCTION(BlueprintCallable, Category = "Skill Cooldown")
	void ResetCooldown();

protected:

	UPROPERTY(meta = (BindWidget))
	class UTextBlock* CooldownText;


public:
	UFUNCTION()
	void OnSkillCooldownStartedHandler(float TotalCooldown);

	UFUNCTION()
	void OnSkillCooldownUpdatedHandler(float RemainingTime);

	UFUNCTION()
	void OnSkillCooldownFinishedHandler();
};