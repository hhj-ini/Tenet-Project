// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameMode.h"
#include "WTGameMode.h"
#include "Blueprint/UserWidget.h"
#include "UI/WTTopBar.h"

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
	static ConstructorHelpers::FClassFinder<UUserWidget> TopBarWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_TopBar.WBP_TopBar_C"));
	check(TopBarWidgetClassRef.Class);
	TopBarWidgetClass = TopBarWidgetClassRef.Class;
}

void AWTGameMode::BeginPlay()
{
	Super::BeginPlay();

	StartTimer();
}

void AWTGameMode::StartTimer()
{
	if (TopBarWidgetClass && !TopBarWidget)
	{
		APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
		ensure(PlayerController);

		if (PlayerController)
		{
			TopBarWidget = CreateWidget<UWTTopBar>(PlayerController, TopBarWidgetClass);
			if (TopBarWidget)
			{
				TopBarWidget->AddToViewport();
			}
		}
	}
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &AWTGameMode::UpdateTimer, 1.0f, true);
	ChangeTimerText();
}

void AWTGameMode::StopTimer()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
}

void AWTGameMode::ChangeTimerText()
{
	if (TotalTime >= 120.f && TotalTime < 121.f)
	{
		TopBarWidget->SetTimerTextColor(FLinearColor::Yellow);
	}
	else if (TotalTime >= 180.f && TotalTime < 181.f)
	{
		TopBarWidget->SetTimerTextColor(FLinearColor::Red);
	}

	if (TopBarWidget)
	{
		TopBarWidget->SetTimerText(CreateTimerText(TotalTime));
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
	if (TopBarWidget)
	{
		TotalTime += 1.0f;
		
		if (TotalTime >= 210.f)
		{
			StopTimer();
			TotalTime = 0;
			// 게임 종료 처리
		}
		// UI 업데이트 처리
		ChangeTimerText();
	}

}
 