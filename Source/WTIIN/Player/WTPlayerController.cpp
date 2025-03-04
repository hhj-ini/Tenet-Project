// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"
#include "UI/WTHUDWidget.h"
#include "UI/WTSkillCooldownWidget.h"
#include "UI/WTTopBar.h"
#include "Blueprint/UserWidget.h"
#include "Game/WTGameState.h"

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

	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTPlayerController::RefreshTimer, 1.0f, true);
}

void AWTPlayerController::RefreshTimer()
{
	AWTGameState* GameState = Cast<AWTGameState>(GetWorld()->GetGameState());
	
	float NewTime = GameState->GetRemainingTime();

	ChangeTimerText(NewTime);
}

void AWTPlayerController::ChangeTimerText(float RemainingTime)
{
	float NewTime = RemainingTime;

	UE_LOG(LogTemp, Log, TEXT("%s - %f"), TEXT("ChangeTimerText"), NewTime);
	if (WTTopBarWidget)
	{
		WTTopBarWidget->SetTimerText(CreateTimerText(NewTime));
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("WTTopBarWidget is Null"));
	}

	if (NewTime > 30.0f && NewTime <= 90.0f)
	{
		WTTopBarWidget->SetTimerTextColor(FLinearColor::Yellow);
	}
	else if (NewTime <= 30.0f)
	{
		WTTopBarWidget->SetTimerTextColor(FLinearColor::Red);
	}
}

FText AWTPlayerController::CreateTimerText(const float& seconds)
{
	UE_LOG(LogTemp, Log, TEXT("%s - %f"), TEXT("CreateTimerText"), seconds);
	int32 Minutes = FMath::FloorToInt(seconds / 60);
	int32 Seconds = FMath::FloorToInt(seconds) % 60;
	FString Result = FString::Printf(TEXT("%d:%02d"), Minutes, Seconds);

	return FText::FromString(Result);
}