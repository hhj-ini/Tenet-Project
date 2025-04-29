// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UI/WTSkillCooldownWidget.h"
#include "WTSkillButtonWidget.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnSkillTouchStartedDelegate, const FGeometry&, const FPointerEvent&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnSkillTouchMovedDelegate, const FGeometry&, const FPointerEvent&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnSkillTouchEndedDelegate, const FGeometry&, const FPointerEvent&);

/**
 *
 */
UCLASS()
class WTIIN_API UWTSkillButtonWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	class AWTPlayerController* GetWTPlayerController();

public:
	UPROPERTY(meta = (BindWidget))
	class UImage* SkillButtonImage;

	FOnSkillTouchStartedDelegate OnSkillTouchStarted;
	FOnSkillTouchMovedDelegate OnSkillTouchMoved;
	FOnSkillTouchEndedDelegate OnSkillTouchEnded;

	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;

private:
	bool bIsButtenPressed = false;

public:
	UFUNCTION(BlueprintCallable, Category = "Skill")
	class UWTSkillCooldownWidget* GetSkillCooldownWidget() const;
};