// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameState.h"

#include "GameFramework/PlayerState.h"
#include "Player/WTPlayerController.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"

AWTGameState::AWTGameState()
{
	TeamScore.Add(0);
	TeamScore.Add(0);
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
	DOREPLIFETIME(AWTGameState, TeamScore);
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

void AWTGameState::OnRep_TeamScore()
{
	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		AWTPlayerController* WTController = Cast<AWTPlayerController>(PlayerController);
		if (WTController && WTController->IsLocalController())
		{
			WTController->UpdateTeamScore(TeamScore[0], TeamScore[1]);
		}
	}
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

