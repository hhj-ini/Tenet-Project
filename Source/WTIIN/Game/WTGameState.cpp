// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameState.h"

#include "GameFramework/PlayerState.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"
#include "WTIIN.h"
#include "Game/WTPlayerState.h"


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
			// 1) 컨트롤러 인터페이스 & 로컬 여부 체크
			IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
			if (!WTController || !PlayerController->IsLocalController())
				continue;

			// 2) PlayerState가 반드시 존재하는지 확인
			AWTPlayerState* PS = Cast<AWTPlayerState>(PlayerController->PlayerState);
			if (!PS)
			{
				UE_LOG(LogTemp, Warning, TEXT("OnRep_RemainingTime: PlayerState is null for %s"), *PlayerController->GetName());
				continue;
			}

			// 3) 안전하게 팀 정보 읽어오기
			uint8 PersonalTeam = PS->GetTeam();
			bool PersonalResult = GetGameResult(PersonalTeam);

			// 4) 결과 UI 호출
			WTController->ShowResultWidget(PersonalResult);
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

bool AWTGameState::GetGameResult(uint8 InTeam)
{
	uint8 EnemyTeam = (~InTeam) & (1);
	return TeamScore[InTeam] > TeamScore[EnemyTeam];
}
