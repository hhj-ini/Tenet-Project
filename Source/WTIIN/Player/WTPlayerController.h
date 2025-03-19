// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Actor/WTTargetIndicator.h"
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

// Player Input Button Section
public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTAttackButton> AttackButtonClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTAttackButton> AttackButtonWidget;

private:
	bool bIsAttackButtonPressed = false;
	FVector2D AttackButtonInitialPosition;

	// 새로운 델리게이트 핸들러 선언 (UFUNCTION 필요)
public:
	UFUNCTION()
	void OnAttackButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnAttackButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnAttackButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

public:
	bool IsAttackButtonPressed() const { return bIsAttackButtonPressed; }

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTSkillButtonWidget> SkillButtonClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTSkillButtonWidget> SkillButtonWidget;

// Indicator Section
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Indicator)
	TObjectPtr<class UWTShowSkillRangeComponent> ShowSkillRangeComponent;

// Attack Indicator Sectoin
public:
	// 저장된 최종 어택 인디케이터 위치를 반환하는 getter
	FORCEINLINE FVector GetFinalAttackIndicatorLocation() const { return FinalAttackIndicatorLocation; }
private:
	UPROPERTY()
	AWTTargetIndicator* CurrentAttackIndicator;

	// 기존 변수들 외에 최종 어택 인디케이터 위치를 저장할 멤버 변수 추가
	FVector FinalAttackIndicatorLocation;

};
