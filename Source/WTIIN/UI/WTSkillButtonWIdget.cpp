// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSkillButtonWidget.h"
#include "Components/Button.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanelSlot.h"
#include "Blueprint/WidgetTree.h"
#include "Player/WTPlayerController.h"
#include "Character/WTCharacterPlayer.h"
#include "Blueprint/DragDropOperation.h"

void UWTSkillButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetIsFocusable(false);
	bIsButtonPressed = false;
	bAnimatingReturn = false;
	CurrentKnobOffset = FVector2D::ZeroVector;

	if (DraggingSkillButton)
	{
		DraggingSkillButton->SetVisibility(ESlateVisibility::Hidden);
		// 초기 노브 위치를 0으로 설정
		DraggingSkillButton->SetRenderTranslation(FVector2D::ZeroVector);
	}
	if (SkillGuideImage)
	{
		SkillGuideImage->SetVisibility(ESlateVisibility::Hidden);
	}
}

void UWTSkillButtonWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// 드래그 이미지와, 가이드 이미지를 숨기는 분기
	if (auto* PlayerController = GetWTPlayerController())
	{
		if (!PlayerController->GetPawn<AWTCharacterPlayer>()->IsUsingSkillJoystick())
		{
			DraggingSkillButton->SetVisibility(ESlateVisibility::Collapsed);
			SkillGuideImage->SetVisibility(ESlateVisibility::Collapsed);
		}
	}

	if (bAnimatingReturn)
	{
		// 부드럽게 중앙으로 복귀 (보간)
		CurrentKnobOffset = FMath::Vector2DInterpTo(CurrentKnobOffset, FVector2D::ZeroVector, InDeltaTime, ReturnSpeed);
		UpdateKnobPosition(CurrentKnobOffset);

		if (CurrentKnobOffset.Size() < 1.0f)
		{
			CurrentKnobOffset = FVector2D::ZeroVector;
			bAnimatingReturn = false;
			if (DraggingSkillButton) 
			{
				DraggingSkillButton->SetVisibility(ESlateVisibility::Hidden);
			}
			if (SkillGuideImage)
			{
				SkillGuideImage->SetVisibility(ESlateVisibility::Hidden);
			}
		}
	}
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
	// SkillButtonImage의 로컬 좌표에서 터치한 위치가 유효한지 확인
	FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
	FVector2D SkillButtonLocalPosition = SkillButtonImage->GetCachedGeometry().GetAbsolutePosition() +
		(SkillButtonImage->GetCachedGeometry().GetLocalSize() * 0.5f);
	// SkillButtonImage의 절대 중심을 위젯의 로컬 좌표로 변환
	JoystickCenter = InGeometry.AbsoluteToLocal(SkillButtonLocalPosition);

	// 터치 위치가 조이스틱 영역 내부인지 판단 (여기서는 단순히 SkillButtonImage의 영역을 체크)
	if (SkillButtonImage->GetCachedGeometry().IsUnderLocation(InGestureEvent.GetScreenSpacePosition()))
	{
		bIsButtonPressed = true;
		bAnimatingReturn = false;

		if (DraggingSkillButton)
		{
			DraggingSkillButton->SetVisibility(ESlateVisibility::Visible);
			DraggingSkillButton->SetRenderOpacity(0.5f);
			CurrentKnobOffset = FVector2D::ZeroVector;
			UpdateKnobPosition(CurrentKnobOffset);
		}
		if (SkillGuideImage)
		{
			SkillGuideImage->SetVisibility(ESlateVisibility::Visible);
			SkillGuideImage->SetRenderOpacity(0.5f);
		}

		OnSkillTouchStarted.Broadcast(InGeometry, InGestureEvent);
		return FReply::Handled().CaptureMouse(GetCachedWidget().ToSharedRef());
	}
	return FReply::Unhandled();;
}

FReply UWTSkillButtonWidget::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	if (bIsButtonPressed)
	{
		// 터치 위치를 UWTAttackButton 위젯의 로컬 좌표로 변환
		FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
		// 로컬 좌표 기준으로 터치 위치와 조이스틱 중심 사이의 Delta 계산
		FVector2D Delta = LocalTouchPos - JoystickCenter + 100; // 100은 Dragging 이미지의 절반

		// 최대 이동 반지름 계산 (CircleGuideImage의 반지름 사용, 기본값 200)
		float MaxRadius = 200.0f;
		if (SkillGuideImage)
		{
			if (UCanvasPanelSlot* CanvasSlotCircle = Cast<UCanvasPanelSlot>(SkillGuideImage->Slot))
			{
				FVector2D CircleSize = CanvasSlotCircle->GetSize();
				MaxRadius = CircleSize.X * 0.5f;
			}
		}

		if (Delta.Size() > MaxRadius)
		{
			Delta = Delta.GetSafeNormal() * MaxRadius;
		}
		CurrentKnobOffset = Delta;
		UpdateKnobPosition(CurrentKnobOffset);

		OnSkillTouchMoved.Broadcast(InGeometry, InGestureEvent);
		return FReply::Handled();
	}
	return FReply::Unhandled();
}

FReply UWTSkillButtonWidget::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	if (bIsButtonPressed)
	{
		bIsButtonPressed = false;
		bAnimatingReturn = true;

		OnSkillTouchEnded.Broadcast(InGeometry, InGestureEvent);
		return FReply::Handled().ReleaseMouseCapture();;
	}
	return FReply::Unhandled();
}

void UWTSkillButtonWidget::UpdateKnobPosition(const FVector2D& Delta)
{
	if (DraggingSkillButton)
	{
		DraggingSkillButton->SetRenderTranslation(Delta);
	}

}

UWTSkillCooldownWidget* UWTSkillButtonWidget::GetSkillCooldownWidget() const
{
	// 블루프린트에서 "CooldownWidget"이라는 이름으로 바인딩한 위젯을 찾아 반환
	if (WidgetTree)
	{
		return Cast<UWTSkillCooldownWidget>(WidgetTree->FindWidget(TEXT("CooldownWidget")));
	}
	return nullptr;
}
