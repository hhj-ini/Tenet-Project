// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTLoadingBeforeIngame.h"

void UWTLoadingBeforeIngame::WidgetEnd()
{
	FTimerHandle EndHandle;
	GetWorld()->GetTimerManager().SetTimer(EndHandle, FTimerDelegate::CreateLambda([this] {
		RemoveFromParent();
		}), 1.25f, false);

	PlayAnimation(FadeOut);
}
