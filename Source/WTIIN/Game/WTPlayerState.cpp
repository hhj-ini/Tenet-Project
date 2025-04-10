// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTPlayerState.h"
#include "Net/UnrealNetwork.h"

AWTPlayerState::AWTPlayerState()
{
	Team = 0;	// 일단 red 팀으로 지정
}

void AWTPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTPlayerState, Team);
}
