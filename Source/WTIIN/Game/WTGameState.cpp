// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameState.h"

#include "GameFramework/PlayerState.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "Net/UnrealNetwork.h"
#include "EngineUtils.h"
#include "WTIIN.h"
#include "Game/WTPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Player/WTPlayerController.h"
#include "WTIINNetwork.h"

AWTGameState::AWTGameState() :RedTeamScore(0), BlueTeamScore(0), RedButtonState(0), BlueButtonState(0)
{
}

void AWTGameState::BeginPlay()
{
	Super::BeginPlay();
}

void AWTGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTGameState, RemainingTime);
	DOREPLIFETIME(AWTGameState, SelectCharacterRemainingTime);
	DOREPLIFETIME(AWTGameState, RedTeamScore);
	DOREPLIFETIME(AWTGameState, BlueTeamScore);
}

void AWTGameState::NotifyPlayerJoined(APlayerState* InPlayerState)
{
#if WITH_EDITOR
#else
	if (!JoinedPlayerArray.Contains(InPlayerState))
	{
		JoinedPlayerArray.Add(InPlayerState);

		if (JoinedPlayerArray.Num() >= MAX_GAME_PLAYER_NUM)
		{
			AWTPlayerController* WTController = Cast<AWTPlayerController>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
			if (WTController)
			{
				WTController->EndLoading();
			}
		}
	}
#endif
}

void AWTGameState::OnRep_RemainingTime()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC);
	if (!WTPC)
	{
		return;
	}
	WTPC->ChangeTimerText(RemainingTime);
	if (RemainingTime <= 0.f)
	{
		// 1) 컨트롤러 & 로컬 여부 체크
		

		// 2) PlayerState가 반드시 존재하는지 확인
		AWTPlayerState* PS = Cast<AWTPlayerState>(PC->PlayerState);
		if (!PS)
		{
			UE_LOG(LogTemp, Warning, TEXT("OnRep_RemainingTime: PlayerState is null for %s"), *PC->GetName());
			return;
		}

		// 3) 안전하게 팀 정보 읽어오기
		uint8 PersonalTeam = PS->GetTeam();
		bool PersonalResult = GetGameResult(PersonalTeam);

		// 4) 결과 UI 호출
		WTPC->GameOverWidget();
		WTPC->SetControllerInput(false);
		//WTPC->ShowResultWidget(PersonalResult);
	}
}

void AWTGameState::OnRep_SelectCharacterRemainingTime()
{
	IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (WTController)
	{
		WTController->UpdateSelectCharacterRemainingTime(SelectCharacterRemainingTime);
	}
}

void AWTGameState::OnRep_RedTeamScore()
{
	IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (WTController)
	{
		WTController->UpdateTeamScore(RedTeamScore, 0);
	}
}

void AWTGameState::OnRep_BlueTeamScore()
{
	IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	if (WTController)
	{
		WTController->UpdateTeamScore(BlueTeamScore, 1);
	}
}

bool AWTGameState::GetGameResult(uint8 InTeam)
{
	bool bIsRedTeam = !(static_cast<bool>(InTeam));
	return bIsRedTeam ? RedTeamScore > BlueTeamScore : BlueTeamScore > RedTeamScore;
}
