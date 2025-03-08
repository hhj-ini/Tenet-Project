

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
	if (!DraggingAttackButtonImage) return;

	// 뷰포트의 좌표계를 기준으로 절대 좌표 -> 로컬 좌표로 변환
	FGeometry ViewportGeometry = UWidgetLayoutLibrary::GetViewportWidgetGeometry(this);
	FVector2D LocalPosition = ViewportGeometry.AbsoluteToLocal(ScreenPosition);

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(DraggingAttackButtonImage->Slot))
	{
		// 앵커와 정렬을 중앙으로 설정하여 올바른 기준점에서 이동하게 함
		CanvasSlot->SetAnchors(FAnchors(0.0f, 0.0f));
		CanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		CanvasSlot->SetPosition(LocalPosition);
	}

	// 드래깅 이미지 보이기 및 투명도 설정
	DraggingAttackButtonImage->SetVisibility(ESlateVisibility::Visible);
	DraggingAttackButtonImage->SetRenderOpacity(0.5f);
}