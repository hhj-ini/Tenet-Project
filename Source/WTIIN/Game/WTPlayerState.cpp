// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "Character/WTCharacterBase.h"
#include "WTIIN.h"
#include "EngineUtils.h"
#include "Interface/WTPlayerControllerInterface.h"

AWTPlayerState::AWTPlayerState()
{
	Team = false;	// 일단 red 팀으로 지정
	Character = ECharacterType::None;
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
}

void AWTPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTPlayerState, Team);
	DOREPLIFETIME(AWTPlayerState, Character);
}

void AWTPlayerState::OnRep_Team()
{
	SetupWithTeamInfo();
}

void AWTPlayerState::SetupWithTeamInfo()
{	// 팀 정보가 생겨야지 설정할 수 있는 것들
	AWTCharacterBase* WTCharacter = Cast<AWTCharacterBase>(GetPawn());
	if (WTCharacter)
	{
		WTCharacter->SetTeamCollisionPreset();
	}

	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
		if (WTController && PlayerController->IsLocalController())
		{
			WTController->SetTopBarImage();
			return;
		}
	}
}

void AWTPlayerState::OnRep_CharacterType()
{
	//if (OnCharacterChanged.IsBound())
	//{
	//	UE_LOG(LogWTOrderCheck, Log, TEXT("%s - Is Bound"), Log_GetFuncName);

	//	OnCharacterChanged.Execute(Character);
	//}

	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
		if (WTController && PlayerController->IsLocalController())
		{
			WTController->SetCharacterSelectButton(Character);
			return;
		}
	}
}
