// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "Character/WTCharacterBase.h"

AWTPlayerState::AWTPlayerState()
{
	Team = false;	// 일단 red 팀으로 지정
}

void AWTPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTPlayerState, Team);
}

void AWTPlayerState::OnRep_Team()
{
	if (AController* PC = GetPlayerController())
	{
		AWTCharacterBase* WTCharacter = Cast<AWTCharacterBase>(PC->GetPawn());
		if (WTCharacter)
		{
			WTCharacter->SetTeamCollisionPreset();
		}
	}	
}
