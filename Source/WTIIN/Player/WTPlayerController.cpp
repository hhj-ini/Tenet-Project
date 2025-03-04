// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"
#include "UI/WTHUDWidget.h"
#include "UI/WTSkillCooldownWidget.h"
#include "UI/WTTopBar.h"

AWTPlayerController::AWTPlayerController()
{
	static ConstructorHelpers::FClassFinder<UWTHUDWidget> WTHUDWidgetRef(TEXT("/Game/WTIIN/UI/WBP_WTHUD.WBP_WTHUD_C"));
	if (WTHUDWidgetRef.Class)
	{
		WTHUDWidgetClass = WTHUDWidgetRef.Class;
	}

	// Timer section
	static ConstructorHelpers::FClassFinder<UWTTopBar> TopBarWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_TopBar.WBP_TopBar_C"));
	if (TopBarWidgetClassRef.Class)
	{
		WTTopBarWidgetClass = TopBarWidgetClassRef.Class;
	}
}

void AWTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		FInputModeGameOnly GameOnlyInputMode;
		SetInputMode(GameOnlyInputMode);

		WTHUDWidget = CreateWidget<UWTHUDWidget>(this, WTHUDWidgetClass);
		if (WTHUDWidget)
		{
			WTHUDWidget->AddToViewport();
		}

		
		WTTopBarWidget = CreateWidget<UWTTopBar>(this, WTTopBarWidgetClass);
		if (WTTopBarWidget)
		{
			WTTopBarWidget->AddToViewport();
		}
	}
}

void AWTPlayerController::ChangeTimerText(float RemainingTime)
{
	if (WTTopBarWidget)
	{
		WTTopBarWidget->SetTimerText(WTTopBarWidget->CreateTimerText(RemainingTime));
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("WTTopBarWidget is Null"));
	}

	if (RemainingTime > 30.0f && RemainingTime <= 90.0f)
	{
		WTTopBarWidget->SetTimerTextColor(FLinearColor::Yellow);
	}
	else if (RemainingTime <= 30.0f)
	{
		WTTopBarWidget->SetTimerTextColor(FLinearColor::Red);
	}
}