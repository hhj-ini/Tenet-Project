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
    // 버튼이 눌린 상태로 전환
    bIsButtonPressed = true;

    // 조이스틱 기준점을 MoveButtonBase의 중앙으로 고정 설정
    if (MoveButtonBase)
    {
        // MoveButtonBase의 화면 상 절대 위치와 크기 가져오기
        const FGeometry& BaseGeom = MoveButtonBase->GetCachedGeometry();
        FVector2D AbsBasePos = BaseGeom.GetAbsolutePosition();
        FVector2D AbsBaseSize = BaseGeom.GetAbsoluteSize();
        FVector2D AbsCenter = AbsBasePos + (AbsBaseSize * 0.5f);

        // 절대 화면 좌표를 위젯 로컬 좌표로 변환하여 JoystickCenter에 저장
        JoystickCenter = InGeometry.AbsoluteToLocal(AbsCenter);


        UE_LOG(LogTemp, Warning, TEXT("AttackButtonBase is %s"), TEXT("vaild"));
    }
    else
    {
        // MoveButtonBase 바인딩이 누락된 경우 터치한 지점을 기준점으로 사용
        JoystickCenter = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());


        UE_LOG(LogTemp, Warning, TEXT("AttackButtonBase is %s"), TEXT("valid"));
    }

    // 시각적 피드백: 노브 투명도 및 가이드 표시
    if (DraggingMoveButton)
    {
        DraggingMoveButton->SetRenderOpacity(1.0f);
    }
    if (MoveGuideImage)
    {
        MoveGuideImage->SetVisibility(ESlateVisibility::Visible);
        MoveGuideImage->SetRenderOpacity(0.7f);
    }

    // 터치 시작 이벤트 방송
    OnMoveTouchStarted.Broadcast(InGeometry, InGestureEvent);

    // 마우스(터치) 캡처
    return FReply::Handled().CaptureMouse(GetCachedWidget().ToSharedRef());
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
