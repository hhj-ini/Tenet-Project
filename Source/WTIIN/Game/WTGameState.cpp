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
}

float AWTGameState::GetRemainingTime() const
{
	return RemainingTime;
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

void AWTGameState::ClientRPCRedButtonState_Implementation(uint8 InNewState)
{	// 레드팀 플레이어에게만 정보 전달
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
}

void AWTGameState::ClientRPCBlueButtonState_Implementation(uint8 InNewState)
{	// 블루팀 플레이어에게만 정보 전달
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
}