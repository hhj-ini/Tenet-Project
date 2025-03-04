// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameState.h"

#include "GameFramework/PlayerState.h"
#include "Player/WTPlayerController.h"
#include "Net/UnrealNetwork.h"

AWTGameState::AWTGameState()
{
	
}

void AWTGameState::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		StartTimer();
	}
}

void AWTGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTGameState, RemainingTime);
}

void AWTGameState::OnRep_RemainingTime()
{
	UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("OnRep_RemainingTime"));
	//AWTPlayerController* Controller = Cast<AWTPlayerController>(GetWorld()->GetFirstLocalPlayerFromController());
	//Controller->ChangeTimerText(RemainingTime);
}

void AWTGameState::StartTimer()
{
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &AWTGameState::UpdateTimer, 1.0f, true);
}

void AWTGameState::StopTimer()
{
	GetWorld()->GetTimerManager().ClearTimer(TimerHandle);
}

void AWTGameState::UpdateTimer()
{
	if (HasAuthority())
	{
		RemainingTime -= 1.0f;

		if (RemainingTime <= 0.0f)
		{
			StopTimer();
			RemainingTime = 0;
			// 게임 종료 처리
		}
	}

	// UI 업데이트 처리
	//AWTPlayerController* Controller = Cast<AWTPlayerController>(GetWorld()->GetFirstLocalPlayerFromController());
	//Controller->ChangeTimerText();
}
