// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTLoadingBeforeIngame.h"

void UWTLoadingBeforeIngame::WidgetEnd()
{
	FTimerHandle EndHandle;
	GetWorld()->GetTimerManager().SetTimer(EndHandle, FTimerDelegate::CreateLambda([this] {
		RemoveFromParent();
		}), 0.5f, false);

	PlayAnimation(FadeOut);
}
