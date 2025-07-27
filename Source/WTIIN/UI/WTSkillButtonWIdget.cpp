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
	// SkillButtonImage의 로컬 좌표에서 터치한 위치가 유효한지 확인
	FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());

	// SkillButtonBase의 절대 중심 좌표 가져오기
	FVector2D BaseCenterAbs = SkillButtonBase->GetCachedGeometry().GetAbsolutePosition() +
		(SkillButtonBase->GetCachedGeometry().GetAbsoluteSize() * 0.5f);
	// SkillButtonBase의 절대 중심을 위젯의 로컬 좌표로 변환
	JoystickCenter = InGeometry.AbsoluteToLocal(BaseCenterAbs);

	// 터치 위치가 조이스틱 영역 내부인지 판단 (여기서는 단순히 DraggingSkillButton의 영역을 체크)
	if (InGeometry.IsUnderLocation(InGestureEvent.GetScreenSpacePosition()))
	{
		bIsButtonPressed = true;
		bAnimatingReturn = false;

		if (DraggingSkillButton)
		{
			if (AWTCharacterBase* Char = Cast<AWTCharacterBase>(GetOwningPlayerPawn()))
			{
				FVector Forward = Char->GetActorForwardVector();
				CurrentKnobOffset = FVector2D(Forward.X, Forward.Y).GetSafeNormal();

				UE_LOG(LogTemp, Log, TEXT("SkillButton initial direction: Forward=(%f, %f) → KnobOffset=(%s)"),
					Forward.X, Forward.Y, *CurrentKnobOffset.ToString());
			}
			else
			{
				CurrentKnobOffset = FVector2D::ZeroVector;
				UE_LOG(LogTemp, Warning, TEXT("SkillButton: no pawn, defaulting Offset to ZeroVector"));
			}
			UpdateKnobPosition(CurrentKnobOffset);
		}
		if (SkillGuideImage)
		{
			SkillGuideImage->SetVisibility(ESlateVisibility::Visible);
			SkillGuideImage->SetRenderOpacity(0.7f);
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
		// SkillJoystick 사용 불가 상태면 드래그 무시
		if (auto* PlayerController = GetWTPlayerController())
		{
			if (!PlayerController->GetPawn<AWTCharacterPlayer>()->IsUsingSkillJoystick())
			{
				// 드래그 입력을 무시하고 클릭만 허용
				return FReply::Handled();
			}
		}

		// 터치 위치를 UWTAttackButton 위젯의 로컬 좌표로 변환
		FVector2D LocalTouchPos = InGeometry.AbsoluteToLocal(InGestureEvent.GetScreenSpacePosition());
		// 로컬 좌표 기준으로 터치 위치와 조이스틱 중심 사이의 Delta 계산
		FVector2D Delta = LocalTouchPos - JoystickCenter;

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
