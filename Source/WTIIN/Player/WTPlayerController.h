// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "WTPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AWTPlayerController();

	void Attack();
	void Skill();
	
protected:
	virtual void BeginPlay() override;



// HUD Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTHUDWidget> WTHUDWidgetClass; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTHUDWidget> WTHUDWidget; 

// Timer section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTTopBar> WTTopBarWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTTopBar> WTTopBarWidget;

protected:
	void RefreshTimer();
	
public:
	void ChangeTimerText(float RemainingTime);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTAttackButton> AttackButtonClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTAttackButton> AttackButtonWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTSkillButtonWidget> SkillButtonClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTSkillButtonWidget> SkillButtonWidget;

// Indicator Section
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Indicator)
	TObjectPtr<class UWTShowSkillRangeComponent> ShowSkillRangeComponent;

};
