// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTRespawnProgressBar.h"
#include "Components/ProgressBar.h"
#include "Animation/WidgetAnimation.h"

void UWTRespawnProgressBar::NativeConstruct()
{
    Super::NativeConstruct();

    if (RespawnBar)
    {
        RespawnBar->SetPercent(0.f);
    }

    if (Respawn)
    {
        FWidgetAnimationDynamicEvent FinishedEvent;
        FinishedEvent.BindDynamic(this, &UWTRespawnProgressBar::OnRespawnAnimationEnded);
        BindToAnimationFinished(Respawn, FinishedEvent);

        PlayAnimation(Respawn);
    }
}

void UWTRespawnProgressBar::OnRespawnAnimationEnded()
{
    RemoveFromParent();
}
