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
	CharacterConfirmedFlag = false;
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
}

void AWTPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTPlayerState, Team);
	DOREPLIFETIME(AWTPlayerState, PlayerIndex);
	DOREPLIFETIME(AWTPlayerState, Character);
	DOREPLIFETIME(AWTPlayerState, CharacterConfirmedFlag);
}

void AWTPlayerState::SetCharacterConfirmedFlag()
{	// 완료 버튼 클릭시 호출. 이 변수가 바뀔때는 무조건 true 로 바뀔 때 뿐임.
	CharacterConfirmedFlag = true;
}

ECharacterType AWTPlayerState::GetCharacterType()
{
	return Character;
}

void AWTPlayerState::SetPlayerIndex(uint8 InNewIndex)
{
	PlayerIndex = InNewIndex;
}

uint8 AWTPlayerState::GetPlayerIndex()
{
	return PlayerIndex;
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
	//for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	//{
	//	IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
	//	if (WTController && PlayerController->IsLocalController())
	//	{
	//		WTController;
	//		return;
	//	}
	//}
}

void AWTPlayerState::OnRep_CharacterConfirmedFlag()
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
		if (WTController && PlayerController->IsLocalController())
		{
			WTController->UpdateSelectCharacterConfirmedImage(this);
			UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
			return;
		}
	}
}
