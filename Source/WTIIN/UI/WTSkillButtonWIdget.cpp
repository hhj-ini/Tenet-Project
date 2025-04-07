// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSkillButtonWidget.h"
#include "Components/Button.h"
#include "Blueprint/WidgetTree.h"
#include "Player/WTPlayerController.h"
#include "Blueprint/DragDropOperation.h"

void UWTSkillButtonWidget::NativeConstruct()
{
	Super::NativeConstruct();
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
	bIsButtenPressed = true;
	if (SkillButtonImage)
	{
		OnSkillTouchStarted.Broadcast(InGeometry, InGestureEvent);
		return FReply::Handled();
	}
	return FReply::Unhandled();
}

FReply UWTSkillButtonWidget::NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	if (bIsButtenPressed && SkillButtonImage)
	{
		OnSkillTouchMoved.Broadcast(InGeometry, InGestureEvent);
		return FReply::Handled();
	}
	return FReply::Unhandled();
}

FReply UWTSkillButtonWidget::NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
{
	bIsButtenPressed = false;
	if (SkillButtonImage)
	{
		OnSkillTouchEnded.Broadcast(InGeometry, InGestureEvent);
		return FReply::Handled();
	}
	return FReply::Unhandled();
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
