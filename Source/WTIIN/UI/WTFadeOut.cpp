// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTFadeOut.h"
#include "Animation/WidgetAnimation.h"

void UWTFadeOut::NativeConstruct()
{
	Super::NativeConstruct();

	if (FadeOutAnimation)
	{
		FWidgetAnimationDynamicEvent FinishedEvent;
		FinishedEvent.BindDynamic(this, &UWTFadeOut::OnFadeOutAnimationFinished);
		BindToAnimationFinished(FadeOutAnimation, FinishedEvent);

		PlayAnimation(FadeOutAnimation);
		UE_LOG(LogTemp, Warning, TEXT("FadeOutAnimation Play"));
	}
}

void UWTFadeOut::OnFadeOutAnimationFinished()
{
	UE_LOG(LogTemp, Warning, TEXT("UWTFadeOut::OnFadeOutAnimationFinished"));
	OnFadeOutFinished.Broadcast();
}
