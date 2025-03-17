// Fill out your copyright notice in the Description page of Project Settings.


#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "WTAttackButton.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAttackTouchStartedDelegate, const FGeometry&, const FPointerEvent&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAttackTouchMovedDelegate, const FGeometry&, const FPointerEvent&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAttackTouchEndedDelegate, const FGeometry&, const FPointerEvent&);

UCLASS()
class WTIIN_API UWTAttackButton : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

public:
	UPROPERTY(meta = (BindWidget))
	UImage* AttackButtonImage;

	UPROPERTY(meta = (BindWidget))
	UImage* DraggingAttackButtonImage;

	UPROPERTY(meta = (BindWidget))
	UImage* CircleGuideImage;

public:
	// 터치 이벤트
	FOnAttackTouchStartedDelegate OnAttackTouchStarted;
	FOnAttackTouchMovedDelegate OnAttackTouchMoved;
	FOnAttackTouchEndedDelegate OnAttackTouchEnded;

	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;

private:
	bool bIsButtonPressed = false;

	void UpdateDraggingImagePosition(const FVector2D& ScreenPosition);
};
