// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameState.h"

#include "GameFramework/PlayerState.h"
#include "Player/WTPlayerController.h"
#include "Net/UnrealNetwork.h"

AWTGameState::AWTGameState()
{
	Team = 0;	// 일단 red 팀으로 지정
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


float AWTGameState::GetRemainingTime() const
{
	return RemainingTime;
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
}
