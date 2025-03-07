// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTAttackButton.h"
#include "Components/Button.h"
#include "Player/WTPlayerController.h"

void UWTAttackButton::NativeConstruct()
{
	Super::NativeConstruct();

	if (AttackButton)
	{
		AttackButton->OnClicked.AddDynamic(this, &UWTAttackButton::OnAttackButtonClicked);
	}
}

void UWTAttackButton::OnAttackButtonClicked()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC);
		if (WTPC)
		{
			WTPC->Attack();
		}
	}
}

FReply UWTAttackButton::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	OnAttackTouchStarted.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}

FReply UWTAttackButton::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	OnAttackTouchMoved.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}

FReply UWTAttackButton::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	OnAttackTouchEnded.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}
