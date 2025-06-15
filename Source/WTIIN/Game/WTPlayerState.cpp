// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "Character/WTCharacterBase.h"
#include "Character/WTCharacterPlayer.h"
#include "WTIIN.h"
#include "EngineUtils.h"
#include "Interface/WTPlayerControllerInterface.h"

// 임시
#include "Player/WTPlayerController.h"
#include "UI/WTBattleResult.h"

AWTPlayerState::AWTPlayerState()
{
	Team = 0;	// 일단 red 팀으로 지정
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
	DOREPLIFETIME_CONDITION(AWTPlayerState, KillCount, COND_Dynamic);
	DOREPLIFETIME_CONDITION(AWTPlayerState, DeathCount, COND_Dynamic);
	DOREPLIFETIME_CONDITION(AWTPlayerState, AssistCount, COND_Dynamic);
}

void AWTPlayerState::GetReplicatedCustomConditionState(FCustomPropertyConditionState& OutActiveState) const
{
	Super::GetReplicatedCustomConditionState(OutActiveState);

	DOREPDYNAMICCONDITION_INITCONDITION_FAST(AWTPlayerState, KillCount, COND_Never);
	DOREPDYNAMICCONDITION_INITCONDITION_FAST(AWTPlayerState, DeathCount, COND_Never);
	DOREPDYNAMICCONDITION_INITCONDITION_FAST(AWTPlayerState, AssistCount, COND_Never);
}

void AWTPlayerState::SetCharacterConfirmedFlag()
{	// 완료 버튼 클릭시 호출. 이 변수가 바뀔때는 무조건 true 로 바뀔 때 뿐임.
	CharacterConfirmedFlag = true;
}

ECharacterType AWTPlayerState::GetCharacterType() const 
{
	return Character;
}

void AWTPlayerState::SetPlayerIndex(uint8 InNewIndex)
{
	PlayerIndex = InNewIndex;
}

uint8 AWTPlayerState::GetPlayerIndex() const
{
	return PlayerIndex;
}

void AWTPlayerState::OnRep_Team()
{
	SetupWithTeamInfo();

	// 소유 Pawn이 있으면, 그 Pawn 캐릭터에 색상 갱신을 요청
	if (APawn* P = GetPawn())
	{
		if (AWTCharacterBase* WTChar = Cast<AWTCharacterBase>(P))
		{
			if (AWTCharacterPlayer* PlayerChar = Cast<AWTCharacterPlayer>(P))
			{
				// Possess가 완료되지 않은 경우를 대비해 타이머로 지연 호출
				FTimerHandle TimerHandle;
				P->GetWorldTimerManager().SetTimer(TimerHandle, [PlayerChar, Team = Team]()
					{
						if (PlayerChar->IsLocallyControlled())
						{
							const bool bInvert = (Team == 0);
							PlayerChar->SetInvertInput(bInvert);
						}
					}, 0.1f, false); // 0.2초 후 한 번 실행
			}

			// 팀 복제 직후, 약간의 딜레이를 주어 캐릭터에서 UpdateIndicatorColors()를 호출
			FTimerHandle DelayHandle;
			WTChar->GetWorldTimerManager().SetTimer(DelayHandle, [WTChar]()
				{
					WTChar->UpdateIndicatorColors();
				}, 0.1f, false);
		}
	}

	// 강제로 모든 캐릭터 색상 갱신” 요청
	for (TActorIterator<AWTCharacterBase> It(GetWorld()); It; ++It)
	{
		AWTCharacterBase* OtherChar = *It;
		if (OtherChar)
		{
			// 각 캐릭터마다 바로 UpdateIndicatorColors() 호출
			OtherChar->UpdateIndicatorColors();
		}
	}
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

TMultiMap<uint8, ECharacterType> AWTPlayerState::GetTeamCharPairMap()
{
	TMultiMap<uint8, ECharacterType> Result;

	for (AWTPlayerState* WTPS : TActorRange<AWTPlayerState>(GetWorld()))
	{
		Result.Add(WTPS->Team, WTPS->Character);
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s - %d, %d"), Log_GetFuncName, WTPS->Team, WTPS->Character);
	}

	return Result;
}

void AWTPlayerState::OnRep_CharacterConfirmedFlag()
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
		if (WTController && PlayerController->IsLocalController())
		{
			if (!IsValid(PlayerController)) return;

			WTController->UpdateSelectCharacterConfirmedImage(this);
			UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
			return;
		}
	}
}

void AWTPlayerState::SetPlayInfoRepCondition()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
	DOREPDYNAMICCONDITION_SETCONDITION_FAST(AWTPlayerState, KillCount, COND_OwnerOnly);
	DOREPDYNAMICCONDITION_SETCONDITION_FAST(AWTPlayerState, DeathCount, COND_OwnerOnly);
	DOREPDYNAMICCONDITION_SETCONDITION_FAST(AWTPlayerState, AssistCount, COND_OwnerOnly);
}

void AWTPlayerState::OnRep_KillCount()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s - %d"), Log_GetFuncName, KillCount);

	for (AWTPlayerController* PlayerController : TActorRange<AWTPlayerController>(GetWorld()))
	{
		
		if (PlayerController->IsLocalController())
		{
			if (!IsValid(PlayerController)) return;

			PlayerController->WTBattleResultWidget->SetTextKill(KillCount);
			UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
			return;
		}
	}
}

void AWTPlayerState::OnRep_DeathCount()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s - %d"), Log_GetFuncName, DeathCount);

	for (AWTPlayerController* PlayerController : TActorRange<AWTPlayerController>(GetWorld()))
	{

		if (PlayerController->IsLocalController())
		{
			if (!IsValid(PlayerController)) return;

			PlayerController->WTBattleResultWidget->SetTextDeath(DeathCount);
			UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
			return;
		}
	}
}

void AWTPlayerState::OnRep_AssistCount()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s - %d"), Log_GetFuncName, AssistCount);

	for (AWTPlayerController* PlayerController : TActorRange<AWTPlayerController>(GetWorld()))
	{

		if (PlayerController->IsLocalController())
		{
			if (!IsValid(PlayerController)) return;

			PlayerController->WTBattleResultWidget->SetTextAssist(AssistCount);
			UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
			return;
		}
	}
}
