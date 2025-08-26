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

	// 베이스 이미지와, 가이드 이미지를 숨기는 분기
	//if (auto* PlayerController = GetWTPlayerController())
	//{
	//	if (!PlayerController->GetPawn<AWTCharacterPlayer>()->IsUsingSkillJoystick())
	//	{
	//		SkillButtonBase->SetVisibility(ESlateVisibility::Collapsed);
	//		SkillGuideImage->SetVisibility(ESlateVisibility::Collapsed);
	//	}
	//}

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
		if (SkillGuideImage)
		{
			SkillGuideImage->SetVisibility(ESlateVisibility::Hidden);
		}
		if (SkillButtonBase)
		{
			SkillButtonBase->SetRenderOpacity(0.0f);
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
	// 버튼이 눌린 상태로 전환
	bIsButtonPressed = true;
	bHasDraggedBeyondDeadzone = false;  
	// 조이스틱 기준점을 SkillButtonBase의 중앙으로 고정 설정
	if (SkillButtonBase)
	{
		// SkillButtonBase의 화면 상 절대 위치와 크기 가져오기
		const FGeometry& BaseGeom = SkillButtonBase->GetCachedGeometry();
		FVector2D AbsBasePos = BaseGeom.GetAbsolutePosition();
		FVector2D AbsBaseSize = BaseGeom.GetAbsoluteSize();
		FVector2D AbsCenter = AbsBasePos + (AbsBaseSize * 0.5f);

		// 절대 화면 좌표를 위젯 로컬 좌표로 변환하여 JoystickCenter에 저장
		JoystickCenter = InGeometry.AbsoluteToLocal(AbsCenter);

		SkillButtonBase->SetRenderOpacity(1.0f);
	}
	else
	{
		// SkillButtonBase 바인딩이 누락된 경우 터치한 지점을 기준점으로 사용
		JoystickCenter = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
	}

	// 시각적 피드백: 노브 투명도 및 가이드 표시
	if (DraggingSkillButton)
	{
		DraggingSkillButton->SetRenderOpacity(1.0f);
	}
	if (SkillGuideImage)
	{
		SkillGuideImage->SetVisibility(ESlateVisibility::Visible);
		SkillGuideImage->SetRenderOpacity(0.7f);
	}

	// 터치 시작 이벤트 방송
	OnSkillTouchStarted.Broadcast(InGeometry, InGestureEvent);

	// 마우스(터치) 캡처
	return FReply::Handled().CaptureMouse(GetCachedWidget().ToSharedRef());
}

FReply UWTSkillButtonWidget::NativeOnTouchMoved(const FGeometry& InGeometry, 
	const FPointerEvent& InGestureEvent)
{
	if (!bIsButtonPressed)
		return FReply::Unhandled();

	// SkillJoystick 사용 불가 상태면 드래그 무시
	if (auto* PlayerController = GetWTPlayerController())
	{
		if (!PlayerController->GetPawn<AWTCharacterPlayer>()->IsUsingSkillJoystick())
			return FReply::Handled();
	}

	// ① 터치 위치 → 로컬 좌표로 변환
	FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(
		InGestureEvent.GetScreenSpacePosition());
	FVector2D Delta = LocalTouchPos - JoystickCenter;

	// ② 데드존: Deadzone 이내면 완전 무시(노브·인디케이터 모두 업데이트 안 함)
	const float Deadzone = 100.0f;
	if (!bHasDraggedBeyondDeadzone)
	{
		// 아직 deadzone 내라면 무시
		if (Delta.Size() < Deadzone)
			return FReply::Handled();

		// 벗어났으니 플래그 세팅
		bHasDraggedBeyondDeadzone = true;
	}

	// ③ Deadzone 이후부터 반경 계산
	float MaxRadius = 200.0f;
	if (SkillGuideImage)
	{
		if (auto* CanvasSlotCircle = Cast<UCanvasPanelSlot>(
			SkillGuideImage->Slot))
		{
			MaxRadius = CanvasSlotCircle->GetSize().X * 0.5f;
		}
	}

	// ④ 최대 반경 클램프
	if (Delta.Size() > MaxRadius)
		Delta = Delta.GetSafeNormal() * MaxRadius;

	// ⑤ 노브 갱신
	CurrentKnobOffset = Delta;
	UpdateKnobPosition(CurrentKnobOffset);

	// ⑥ Controller 쪽 드래그 처리 호출
	OnSkillTouchMoved.Broadcast(InGeometry, InGestureEvent);
	return FReply::Handled();
}

FReply UWTSkillButtonWidget::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	if (bIsButtonPressed)
	{
		bIsButtonPressed = false;
		bAnimatingReturn = false;
		CurrentKnobOffset = FVector2D::ZeroVector;
		UpdateKnobPosition(CurrentKnobOffset);

		if (SkillGuideImage)
		{
			SkillGuideImage->SetVisibility(ESlateVisibility::Hidden);
		}
		if (SkillButtonBase)
		{
			SkillButtonBase->SetRenderOpacity(0.0f);
		}

		OnSkillTouchEnded.Broadcast(InGeometry, InGestureEvent);
		return FReply::Handled().ReleaseMouseCapture();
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
