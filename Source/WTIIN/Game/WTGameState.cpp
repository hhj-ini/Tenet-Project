// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameState.h"

#include "GameFramework/PlayerState.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"
#include "WTIIN.h"

AWTGameState::AWTGameState()
{
	TeamScore.Add(0);
	TeamScore.Add(0);
}

void AWTGameState::BeginPlay()
{
	Super::BeginPlay();
}

void AWTGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTGameState, RemainingTime);
	DOREPLIFETIME(AWTGameState, TeamScore);
	DOREPLIFETIME(AWTGameState, SelectCharacterRemainingTime);
}

void AWTGameState::OnRep_RemainingTime()
{
	if (RemainingTime <= 0.f)
	{
		for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
		{
			IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
			if (WTController && PlayerController->IsLocalController())
			{
				WTController->ShowResultWidget();
			}
		}
	}
}

void AWTGameState::OnRep_SelectCharacterRemainingTime()
{
	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
		if (WTController && PlayerController->IsLocalController())
		{
			WTController->UpdateSelectCharacterRemainingTime(SelectCharacterRemainingTime);
		}
	}
}

void AWTGameState::OnRep_TeamScore()
{
	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
		if (WTController && PlayerController->IsLocalController())
		{
			WTController->UpdateTeamScore(TeamScore[0], TeamScore[1]);
		}
	}
}
