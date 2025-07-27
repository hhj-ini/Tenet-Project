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

FReply UWTAttackButton::NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
    // AttackButtonImage의 로컬 좌표에서 터치한 위치가 유효한지 확인
    FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());

    // AttackButtonBase의 절대 중심 좌표 가져오기
    FVector2D BaseCenterAbs = AttackButtonBase->GetCachedGeometry().GetAbsolutePosition() +
        (AttackButtonBase->GetCachedGeometry().GetAbsoluteSize() * 0.5f);
    // AttackButtonBase의 절대 중심을 위젯의 로컬 좌표로 변환
    JoystickCenter = InGeometry.AbsoluteToLocal(BaseCenterAbs);

    // 터치 위치가 조이스틱 영역 내부인지 판단 (여기서는 단순히 DraggingAttackButton의 영역을 체크)
    if (InGeometry.IsUnderLocation(InGestureEvent.GetScreenSpacePosition()))
    {
        bIsButtonPressed = true;
        bAnimatingReturn = false;

        if (DraggingAttackButton)
        {
            if (AWTCharacterBase* Char = Cast<AWTCharacterBase>(GetOwningPlayerPawn()))
            {
                FVector Forward = Char->GetActorForwardVector();
                CurrentKnobOffset = FVector2D(Forward.X, Forward.Y).GetSafeNormal();

                UE_LOG(LogTemp, Log, TEXT("AttackButton initial direction: Forward=(%f, %f) → KnobOffset=(%s)"),
                    Forward.X, Forward.Y, *CurrentKnobOffset.ToString());
            }
            else
            {
                CurrentKnobOffset = FVector2D::ZeroVector;
                UE_LOG(LogTemp, Warning, TEXT("AttackButton: no pawn, defaulting Offset to ZeroVector"));
            }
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

// RenderTranslation을 이용해 DraggingAttackButtonImage의 위치 업데이트
void UWTAttackButton::UpdateKnobPosition(const FVector2D& Delta)
{
    if (DraggingAttackButton)
    {
        DraggingAttackButton->SetRenderTranslation(Delta);
    }
}
