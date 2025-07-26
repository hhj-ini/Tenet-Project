// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTMoveButtonWidget.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Character/WTCharacterBase.h"
#include "Components/CanvasPanelSlot.h"

void UWTMoveButtonWidget::NativeConstruct()
{
    Super::NativeConstruct();

    SetIsFocusable(false);
    bIsButtonPressed = false;
    bAnimatingReturn = false;
    CurrentKnobOffset = FVector2D::ZeroVector;

    if (DraggingMoveButton)
    {
        // 초기 노브 위치를 0으로 설정
        DraggingMoveButton->SetRenderTranslation(FVector2D::ZeroVector);
    }
    if (MoveGuideImage)
    {
        MoveGuideImage->SetVisibility(ESlateVisibility::Hidden);
    }
}

void UWTMoveButtonWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    // 항상 방향 벡터 계산
    FVector2D Dir = CurrentKnobOffset;
    if (Dir.Size() < 5.0f)
    {
        if (AWTCharacterBase* Char = Cast<AWTCharacterBase>(GetOwningPlayerPawn()))
        {
            FVector Forward = Char->GetActorForwardVector();
            Dir = FVector2D(Forward.X, Forward.Y).GetSafeNormal();
        }
    }
    else
    {
        Dir = Dir.GetSafeNormal();
    }

    CurrentKnobOffset = Dir;
}

FReply UWTMoveButtonWidget::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
    // MoveButtonImage의 로컬 좌표에서 터치한 위치가 유효한지 확인
    FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());

    // MoveButtonBase의 절대 중심 좌표 가져오기
    FVector2D BaseCenterAbs = MoveButtonBase->GetCachedGeometry().GetAbsolutePosition() +
        (MoveButtonBase->GetCachedGeometry().GetAbsoluteSize() * 0.5f);
    // MoveButtonBase의 절대 중심을 위젯의 로컬 좌표로 변환
    JoystickCenter = InGeometry.AbsoluteToLocal(BaseCenterAbs);

    // 터치 위치가 조이스틱 영역 내부인지 판단 (여기서는 단순히 DraggingMoveButton의 영역을 체크)
    if (InGeometry.IsUnderLocation(InGestureEvent.GetScreenSpacePosition()))
    {
        bIsButtonPressed = true;
        bAnimatingReturn = false;

        if (DraggingMoveButton)
        {
            CurrentKnobOffset = FVector2D::ZeroVector;
            UpdateKnobPosition(CurrentKnobOffset);
        }
        if (MoveGuideImage)
        {
            MoveGuideImage->SetVisibility(ESlateVisibility::Visible);
            MoveGuideImage->SetRenderOpacity(0.7f);
        }

        OnMoveTouchStarted.Broadcast(InGeometry, InGestureEvent);
        return FReply::Handled().CaptureMouse(GetCachedWidget().ToSharedRef());
    }
    return FReply::Unhandled();
}

FReply UWTMoveButtonWidget::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
    if (bIsButtonPressed)
    {
        // 터치 위치를 UWTMoveButton 위젯의 로컬 좌표로 변환
        FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
        // 로컬 좌표 기준으로 터치 위치와 조이스틱 중심 사이의 Delta 계산
        FVector2D Delta = LocalTouchPos - JoystickCenter;

        // 최대 이동 반지름 계산 (CircleGuideImage의 반지름 사용, 기본값 240)
        float MaxRadius = 240.0f;
        if (MoveGuideImage)
        {
            if (UCanvasPanelSlot* CanvasSlotCircle = Cast<UCanvasPanelSlot>(MoveGuideImage->Slot))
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

        OnMoveTouchMoved.Broadcast(InGeometry, InGestureEvent);
        return FReply::Handled();
    }
    return FReply::Unhandled();
}

FReply UWTMoveButtonWidget::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
    if (bIsButtonPressed)
    {
        bIsButtonPressed = false;
        bAnimatingReturn = false;                // 애니메이션 비활성화
        CurrentKnobOffset = FVector2D::ZeroVector;
        UpdateKnobPosition(CurrentKnobOffset);   // 바로 중앙으로 이동

        if (MoveGuideImage)
            MoveGuideImage->SetVisibility(ESlateVisibility::Hidden);

        OnMoveTouchEnded.Broadcast(InGeometry, InGestureEvent);
        return FReply::Handled().ReleaseMouseCapture();
    }
    return FReply::Unhandled();
}

void UWTMoveButtonWidget::UpdateKnobPosition(const FVector2D& Delta)
{
    if (DraggingMoveButton)
    {
        DraggingMoveButton->SetRenderTranslation(Delta);
    }
}
