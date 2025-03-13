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
<<<<<<< HEAD
=======
	UE_LOG(LogTemp, Warning, TEXT("NativeOnTouchStarted"));
>>>>>>> 7ead3d2059cc19df51b3aca53ac68275eee80807
	OnSkillTouchStarted.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}

FReply UWTSkillButtonWidget::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
<<<<<<< HEAD
=======
	UE_LOG(LogTemp, Warning, TEXT("NativeOnTouchMoved"));

>>>>>>> 7ead3d2059cc19df51b3aca53ac68275eee80807
	OnSkillTouchMoved.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}

FReply UWTSkillButtonWidget::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
<<<<<<< HEAD
=======
	UE_LOG(LogTemp, Warning, TEXT("NativeOnTouchEnded"));

>>>>>>> 7ead3d2059cc19df51b3aca53ac68275eee80807
	OnSkillTouchEnded.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}
