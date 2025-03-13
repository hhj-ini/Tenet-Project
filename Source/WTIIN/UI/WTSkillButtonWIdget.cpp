// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSkillButtonWidget.h"
#include "Components/Button.h"
#include "Player/WTPlayerController.h"
#include "Blueprint/DragDropOperation.h"

void UWTSkillButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UWTSkillButtonWidget::OnSkillButtonClicked()
{
	GetWTPlayerController()->Skill();
}

AWTPlayerController* UWTSkillButtonWidget::GetWTPlayerController()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC);
		if (WTPC)
		{
			return WTPC;
		}
	}
	return nullptr;
}

FReply UWTSkillButtonWidget::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	UE_LOG(LogTemp, Warning, TEXT("NativeOnTouchStarted"));
	OnSkillTouchStarted.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}

FReply UWTSkillButtonWidget::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	UE_LOG(LogTemp, Warning, TEXT("NativeOnTouchMoved"));

	OnSkillTouchMoved.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}

FReply UWTSkillButtonWidget::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	UE_LOG(LogTemp, Warning, TEXT("NativeOnTouchEnded"));

	OnSkillTouchEnded.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}
