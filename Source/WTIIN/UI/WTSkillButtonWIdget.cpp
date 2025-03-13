// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSkillButtonWidget.h"
#include "Components/Button.h"
#include "Player/WTPlayerController.h"
#include "Blueprint/DragDropOperation.h"

void UWTSkillButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (SkillButton)
	{
		SkillButton->OnClicked.AddDynamic(this, &UWTSkillButtonWidget::OnSkillButtonClicked);
	}
}

FReply UWTSkillButtonWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	UE_LOG(LogTemp, Warning, TEXT("Mouse Button Down Event Triggered"));

	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
	{
		UE_LOG(LogTemp, Warning, TEXT("Skill Button Drag Started"));
		return FReply::Handled().DetectDrag(TakeWidget(), EKeys::LeftMouseButton);
	}

	return FReply::Unhandled();
}

void UWTSkillButtonWidget::NativeOnDragDetected(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent, UDragDropOperation*& OutOperation)
{
	UDragDropOperation* DragOp = NewObject<UDragDropOperation>();
	if (DragOp)
	{
		DragOp->DefaultDragVisual = this;
		OutOperation = DragOp;

		UE_LOG(LogTemp, Warning, TEXT("Skill Button Dragging Initialized"));
	}
}

bool UWTSkillButtonWidget::NativeOnDrop(const FGeometry& MyGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	UE_LOG(LogTemp, Warning, TEXT("Skill Dropped at: %s"), *InDragDropEvent.GetScreenSpacePosition().ToString());
	return true;
}

void UWTSkillButtonWidget::OnSkillButtonClicked()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC);
		if (WTPC)
		{
			WTPC->Skill();
		}
	}
<<<<<<< Updated upstream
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
=======
>>>>>>> Stashed changes
}
