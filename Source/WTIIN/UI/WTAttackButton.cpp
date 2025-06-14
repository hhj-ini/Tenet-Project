#include "WTAttackButton.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/CanvasPanelSlot.h"

void UWTAttackButton::NativeConstruct()
{
    Super::NativeConstruct();

    SetIsFocusable(false);
    bIsButtonPressed = false;
    bAnimatingReturn = false;
    CurrentKnobOffset = FVector2D::ZeroVector;

    if (DraggingAttackButton)
    {
        // 초기 노브 위치를 0으로 설정
        DraggingAttackButton->SetRenderTranslation(FVector2D::ZeroVector);
        DraggingAttackButton->SetRenderOpacity(0.5f);
    }
    if (AttackGuideImage)
    {
        AttackGuideImage->SetVisibility(ESlateVisibility::Hidden);
    }
    if (AttackButtonBase)
    {
        AttackButtonBase->SetRenderOpacity(0.0f);
    }
}

FReply UWTAttackButton::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
    if (!bInputEnabled)
        return FReply::Unhandled();

    // AttackButtonImage의 로컬 좌표에서 터치한 위치가 유효한지 확인
    FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
    FVector2D AttackButtonLocalPosition = AttackButtonBase->GetCachedGeometry().GetAbsolutePosition() +
        (AttackButtonBase->GetCachedGeometry().GetLocalSize() * 0.5f);
    // AttackButtonImage의 절대 중심을 위젯의 로컬 좌표로 변환
    JoystickCenter = InGeometry.AbsoluteToLocal(AttackButtonLocalPosition);

    // 터치 위치가 조이스틱 영역 내부인지 판단 (여기서는 단순히 AttackButtonImage의 영역을 체크)
    if (AttackButtonBase->GetCachedGeometry().IsUnderLocation(InGestureEvent.GetScreenSpacePosition()))
    {
        bIsButtonPressed = true;
        bAnimatingReturn = false;

        if (DraggingAttackButton)
        {
            CurrentKnobOffset = FVector2D::ZeroVector;
            UpdateKnobPosition(CurrentKnobOffset);
            DraggingAttackButton->SetRenderOpacity(1.0f);
        }
        if (AttackGuideImage)
        {
            AttackGuideImage->SetVisibility(ESlateVisibility::Visible);
            AttackGuideImage->SetRenderOpacity(0.7f);
        }
        if (AttackButtonBase)
        {
            AttackButtonBase->SetRenderOpacity(0.5f);
        }

        OnAttackTouchStarted.Broadcast(InGeometry, InGestureEvent);
        return FReply::Handled().CaptureMouse(GetCachedWidget().ToSharedRef());
    }
    return FReply::Unhandled();
}

FReply UWTAttackButton::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
    if (!bInputEnabled)
        return FReply::Unhandled();

    if (bIsButtonPressed)
    {
        // 터치 위치를 UWTAttackButton 위젯의 로컬 좌표로 변환
        FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
        // 로컬 좌표 기준으로 터치 위치와 조이스틱 중심 사이의 Delta 계산
        FVector2D Delta = LocalTouchPos - JoystickCenter + 100; // 100은 Dragging 이미지의 절반

        // 최대 이동 반지름 계산 (CircleGuideImage의 반지름 사용, 기본값 200)
        float MaxRadius = 200.0f;
        if (AttackGuideImage)
        {
            if (UCanvasPanelSlot* CanvasSlotCircle = Cast<UCanvasPanelSlot>(AttackGuideImage->Slot))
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

        OnAttackTouchMoved.Broadcast(InGeometry, InGestureEvent);
        return FReply::Handled();
    }
    return FReply::Unhandled();
}

FReply UWTAttackButton::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
    if (!bInputEnabled)
        return FReply::Unhandled();

    if (bIsButtonPressed)
    {
        bIsButtonPressed = false;
        // 터치 종료 시 중앙으로 복귀 애니메이션 시작
        bAnimatingReturn = true;

        if (DraggingAttackButton)
        {
            DraggingAttackButton->SetRenderOpacity(0.5f);
        }

        OnAttackTouchEnded.Broadcast(InGeometry, InGestureEvent);
        return FReply::Handled().ReleaseMouseCapture();
    }
    return FReply::Unhandled();
}

void UWTAttackButton::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (bAnimatingReturn)
    {
        // 부드럽게 중앙으로 복귀 (보간)
        CurrentKnobOffset = FMath::Vector2DInterpTo(CurrentKnobOffset, FVector2D::ZeroVector, InDeltaTime, ReturnSpeed);
        UpdateKnobPosition(CurrentKnobOffset);

        if (CurrentKnobOffset.Size() < 1.0f)
        {
            CurrentKnobOffset = FVector2D::ZeroVector;
            bAnimatingReturn = false;
            if (AttackGuideImage)
            {
                AttackGuideImage->SetVisibility(ESlateVisibility::Hidden);
            }
            if (AttackButtonBase)
            {
                AttackButtonBase->SetRenderOpacity(0.0f);
            }
        }
    }
}

// RenderTranslation을 이용해 DraggingAttackButtonImage의 위치 업데이트
void UWTAttackButton::UpdateKnobPosition(const FVector2D& Delta)
{
    if (DraggingAttackButton)
    {
        DraggingAttackButton->SetRenderTranslation(Delta);
    }
}

void UWTAttackButton::SetButtonOpacity(float Opacity)
{
    if (DraggingAttackButton)
        DraggingAttackButton->SetRenderOpacity(Opacity);
}

void UWTAttackButton::SetInputEnabled(bool bEnabled)
{
    bInputEnabled = bEnabled;

    SetVisibility(bEnabled ? ESlateVisibility::Visible : ESlateVisibility::HitTestInvisible);

    if (!bEnabled)
    {
        bIsButtonPressed = false;
        bAnimatingReturn = false;
        CurrentKnobOffset = FVector2D::ZeroVector;
        UpdateKnobPosition(CurrentKnobOffset);
    }
}

FReply UWTAttackButton::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if (!bInputEnabled)
        return FReply::Unhandled();

    return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

FReply UWTAttackButton::NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if (!bInputEnabled)
        return FReply::Unhandled();

    return Super::NativeOnMouseMove(InGeometry, InMouseEvent);
}

FReply UWTAttackButton::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
    if (!bInputEnabled)
        return FReply::Unhandled();

    return Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent);
}