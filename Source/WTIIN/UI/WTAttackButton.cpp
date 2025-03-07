

#include "WTAttackButton.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanelSlot.h"


void UWTAttackButton::NativeConstruct()
{
	Super::NativeConstruct();

	SetIsFocusable(false);

	if (DraggingAttackButtonImage)
	{
		DraggingAttackButtonImage->SetVisibility(ESlateVisibility::Hidden);
	}
}

FReply UWTAttackButton::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	if (AttackButtonImage->GetCachedGeometry().IsUnderLocation(InGestureEvent.GetScreenSpacePosition()))
	{
		OnAttackTouchStarted.Broadcast(InGeometry, InGestureEvent);

		bIsButtonPressed = true;

		if (DraggingAttackButtonImage)
		{
			DraggingAttackButtonImage->SetVisibility(ESlateVisibility::Visible);
			DraggingAttackButtonImage->SetRenderOpacity(0.5f); // 살짝 투명하게 (0.5정도 추천)
			UpdateDraggingImagePosition(InGestureEvent.GetScreenSpacePosition());
		}

		return FReply::Handled();
	}
	return FReply::Unhandled();
}

FReply UWTAttackButton::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	if (bIsButtonPressed)
	{
		OnAttackTouchMoved.Broadcast(InGeometry, InGestureEvent);

		UpdateDraggingImagePosition(InGestureEvent.GetScreenSpacePosition());

		return FReply::Handled();
	}
	return FReply::Unhandled();
}

FReply UWTAttackButton::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	if (bIsButtonPressed)
	{
		OnAttackTouchEnded.Broadcast(InGeometry, InGestureEvent);

		bIsButtonPressed = false;

		if (DraggingAttackButtonImage)
		{
			DraggingAttackButtonImage->SetVisibility(ESlateVisibility::Hidden);
		}

		return FReply::Handled();
	}
	return FReply::Unhandled();
}

// NativeTick을 사용할 필요없이 호출되는 위치 업데이트 함수
void UWTAttackButton::UpdateDraggingImagePosition(const FVector2D& ScreenPosition)
{
	if (DraggingAttackButtonImage)
	{
		UE_LOG(LogTemp, Warning, TEXT("Dragging 이미지 위치 업데이트됨: %s"), *ScreenPosition.ToString());

		FGeometry ViewportGeometry = UWidgetLayoutLibrary::GetViewportWidgetGeometry(this);
		FVector2D LocalPosition = ViewportGeometry.AbsoluteToLocal(ScreenPosition);

		if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(DraggingAttackButtonImage->Slot))
		{
			CanvasSlot->SetPosition(LocalPosition);
			CanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));

			UE_LOG(LogTemp, Warning, TEXT("DraggingAttackButtonImage의 위치 설정됨: %s"), *LocalPosition.ToString());
		}

		DraggingAttackButtonImage->SetVisibility(ESlateVisibility::Visible);
		DraggingAttackButtonImage->SetRenderOpacity(0.5f);
	}
}