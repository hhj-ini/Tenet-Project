#include "WTAttackButton.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Character/WTCharacterBase.h"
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

void UWTAttackButton::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    // 항상 방향 벡터 계산
    FVector2D Dir = CurrentKnobOffset;
    if (bIsButtonPressed)
    {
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

    if (!bIsButtonPressed && CurrentKnobOffset.Size() < 1.0f)
    {
        CurrentKnobOffset = FVector2D::ZeroVector;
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

FReply UWTAttackButton::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
    // 버튼이 눌린 상태로 전환
    bIsButtonPressed = true;

    // 조이스틱 기준점을 AttackButtonBase의 중앙으로 고정 설정
    if (AttackButtonBase)
    {
        // AttackButtonBase의 화면 상 절대 위치와 크기 가져오기
        const FGeometry& BaseGeom = AttackButtonBase->GetCachedGeometry();
        FVector2D AbsBasePos = BaseGeom.GetAbsolutePosition();
        FVector2D AbsBaseSize = BaseGeom.GetAbsoluteSize();
        FVector2D AbsCenter = AbsBasePos + (AbsBaseSize * 0.5f);

        // 절대 화면 좌표를 위젯 로컬 좌표로 변환하여 JoystickCenter에 저장
        JoystickCenter = InGeometry.AbsoluteToLocal(AbsCenter);

        AttackButtonBase->SetRenderOpacity(1.0f);
        
    }
    else
    {
        // AttackButtonBase 바인딩이 누락된 경우 터치한 지점을 기준점으로 사용
        JoystickCenter = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
    }

    // 시각적 피드백: 노브 투명도 및 가이드 표시
    if (DraggingAttackButton)
    {
        DraggingAttackButton->SetRenderOpacity(1.0f);
    }
    if (AttackGuideImage)
    {
        AttackGuideImage->SetVisibility(ESlateVisibility::Visible);
        AttackGuideImage->SetRenderOpacity(0.7f);
    }

    // 터치 시작 이벤트 방송
    OnAttackTouchStarted.Broadcast(InGeometry, InGestureEvent);

    // 마우스(터치) 캡처
    return FReply::Handled()
        .CaptureMouse(GetCachedWidget().ToSharedRef());
}


FReply UWTAttackButton::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
    if (bIsButtonPressed)
    {
        // 터치 위치를 UWTAttackButton 위젯의 로컬 좌표로 변환
        FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
        // 로컬 좌표 기준으로 터치 위치와 조이스틱 중심 사이의 Delta 계산
        FVector2D Delta = LocalTouchPos - JoystickCenter;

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
    if (bIsButtonPressed)
    {
        bIsButtonPressed = false;
        bAnimatingReturn = false;
        CurrentKnobOffset = FVector2D::ZeroVector;
        UpdateKnobPosition(CurrentKnobOffset);

        if (DraggingAttackButton)
        {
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

        OnAttackTouchEnded.Broadcast(InGeometry, InGestureEvent);
        return FReply::Handled().ReleaseMouseCapture();
    }
    return FReply::Unhandled();
}

// RenderTranslation을 이용해 DraggingAttackButtonImage의 위치 업데이트
void UWTAttackButton::UpdateKnobPosition(const FVector2D& Delta)
{
    if (DraggingAttackButton)
    {
        DraggingAttackButton->SetRenderTranslation(Delta);
    }
}
