// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameMode.h"
#include "WTGameMode.h"
#include "Blueprint/UserWidget.h"
#include "UI/WTTimerWidget.h"

AWTGameMode::AWTGameMode()
{
	//static ConstructorHelpers::FClassFinder<APawn> ThirdPersonClassRef(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter.BP_ThirdPersonCharacter_C"));
	//if (ThirdPersonClassRef.Class)
	//{
	//	DefaultPawnClass = ThirdPersonClassRef.Class;
	//}
	// DefaultPawnClass

	static ConstructorHelpers::FClassFinder<APawn> DefaultPawnClassRef(TEXT("/Script/Engine.Blueprint'/Game/WTIIN/Blueprint/BP_WTCharacterPlayer.BP_WTCharacterPlayer_C'"));
	if (DefaultPawnClassRef.Class)
	{
		DefaultPawnClass = DefaultPawnClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerClassRef(TEXT("/Script/WTIIN.WTPlayerController"));
	if (PlayerControllerClassRef.Class)
	{
		PlayerControllerClass = PlayerControllerClassRef.Class;
	}

	// Timer section
	static ConstructorHelpers::FClassFinder<UUserWidget> TimerWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_Timer.WBP_Timer_C"));
	check(TimerWidgetClassRef.Class);
	TimerWidgetClass = TimerWidgetClassRef.Class;
}

void AWTGameMode::BeginPlay()
{
	Super::BeginPlay();

	StartTimer();
}

void AWTGameMode::StartTimer()
{
	if (TimerWidgetClass && !TimerWidget)
	{
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		ensure(PlayerController);

		if (PlayerController)
		{
			TimerWidget = CreateWidget<UUserWidget>(PlayerController, TimerWidgetClass);
			if (TimerWidget && TimerWidget->IsA<UWTTimerWidget>())
			{
				TimerWidget->AddToViewport();
			}
		}
	}

	bIsTimerRunning = true;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &AWTGameMode::UpdateTimer, 1.0f, true);
	ChangeTimerText();
}

void AWTGameMode::StopTimer()
{
	bIsTimerRunning = false;
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
}

void AWTGameMode::ChangeTimerText()
{
	UWTTimerWidget* CastTimerWidget = Cast<UWTTimerWidget>(TimerWidget);
	if (CastTimerWidget)
	{
		CastTimerWidget->UpdateTimerText(CreateTimerText(RemainedTime));
	}
}

FText AWTGameMode::CreateTimerText(const float& seconds)
{
	int32 Minutes = FMath::FloorToInt(seconds / 60);
	int32 Seconds = FMath::FloorToInt(seconds) % 60;
	FString Result = FString::Printf(TEXT("%d:%02d"), Minutes, Seconds);

	return FText::FromString(Result);
}

void AWTGameMode::UpdateTimer()
{
	if (bIsTimerRunning)
	{
		RemainedTime -= 1.0f;
		
		if (RemainedTime <= 0)
		{
			StopTimer();
			RemainedTime = 0;

			// 게임 종료 처리
		}
		// UI 업데이트 처리
		ChangeTimerText();
	}
}
 