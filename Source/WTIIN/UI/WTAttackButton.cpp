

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
	if (CircleGuideImage)
	{
		CircleGuideImage->SetVisibility(ESlateVisibility::Hidden);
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
			DraggingAttackButtonImage->SetRenderOpacity(0.5f);
			UpdateDraggingImagePosition(InGestureEvent.GetScreenSpacePosition());
		}

		if (CircleGuideImage)
		{
			CircleGuideImage->SetVisibility(ESlateVisibility::Visible);
			// DragCircleImage의 투명도 및 기타 설정 (필요시)
			CircleGuideImage->SetRenderOpacity(0.5f);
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
		if (CircleGuideImage)
		{
			CircleGuideImage->SetVisibility(ESlateVisibility::Hidden);
		}

		return FReply::Handled();
	}
	return FReply::Unhandled();
}

// NativeTick을 사용할 필요없이 호출되는 위치 업데이트 함수
void UWTAttackButton::UpdateDraggingImagePosition(const FVector2D& ScreenPosition)
{
	if (!DraggingAttackButtonImage) return;

	// 뷰포트 좌표를 로컬 좌표로 변환 (부모 캔버스 기준)
	FGeometry ViewportGeometry = UWidgetLayoutLibrary::GetViewportWidgetGeometry(this);
	FVector2D ParentSize = ViewportGeometry.GetLocalSize();

	// AttackButtonImage의 중심 계산
	FVector2D CircleCenter = AttackButtonImage->GetCachedGeometry().GetAbsolutePosition() +
		(AttackButtonImage->GetCachedGeometry().GetLocalSize() * 0.25f); // 왜 0.25?

	// 현재 터치 위치와 중심의 차이 계산
	FVector2D Delta = ScreenPosition - CircleCenter;
	const float MaxRadius = 50.0f;
	if (Delta.Size() > MaxRadius)
	{
		Delta = Delta.GetSafeNormal() * MaxRadius;
	}

	// 최종적으로 업데이트할 위치 (절대 좌표)
	FVector2D NewPosition = CircleCenter + Delta;
	// 절대 좌표를 뷰포트 로컬 좌표로 변환
	FVector2D LocalPosition = ViewportGeometry.AbsoluteToLocal(NewPosition);
	// 앵커가 (1,1)이므로 부모 캔버스의 오른쪽 하단을 기준으로 오프셋 보정
	FVector2D PositionRelativeToAnchor = LocalPosition - ParentSize;

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(DraggingAttackButtonImage->Slot))
	{
		// 앵커를 오른쪽 하단으로 설정
		CanvasSlot->SetAnchors(FAnchors(1.0f, 1.0f));
		CanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		CanvasSlot->SetPosition(PositionRelativeToAnchor);
	}

	DraggingAttackButtonImage->SetVisibility(ESlateVisibility::Visible);
	DraggingAttackButtonImage->SetRenderOpacity(0.5f);

	// CircleGuideImage의 위치도 AttackButtonImage의 중심으로 설정 (보정 적용)
	if (CircleGuideImage)
	{
		FVector2D LocalCenter = ViewportGeometry.AbsoluteToLocal(CircleCenter);
		FVector2D CenterRelativeToAnchor = LocalCenter - ParentSize;
		if (UCanvasPanelSlot* CanvasSlotCircle = Cast<UCanvasPanelSlot>(CircleGuideImage->Slot))
		{
			CanvasSlotCircle->SetAnchors(FAnchors(1.0f, 1.0f));
			CanvasSlotCircle->SetAlignment(FVector2D(0.5f, 0.5f));
			CanvasSlotCircle->SetPosition(CenterRelativeToAnchor);
		}
	}
}