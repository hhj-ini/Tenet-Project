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
#include "Kismet/GameplayStatics.h"
#include "Game/WTGameState.h"
#include "GameData/WTSaveInfo.h"

AWTPlayerState::AWTPlayerState()
{
	Team = 0;	// 일단 red 팀으로 지정
	Character = ECharacterType::None;
	CharacterConfirmedFlag = false;
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
}

void AWTPlayerState::BeginPlay()
{
	Super::BeginPlay();
#if WITH_EDITOR
#else
	if (GetNetMode() == NM_Client)
	{
		AWTGameState* WTGS = GetWorld() ? GetWorld()->GetGameState<AWTGameState>() : nullptr;
		if (WTGS)
		{
			WTGS->NotifyPlayerJoined(this);
		}
	}
#endif

	if (GetNetMode() == NM_Client)
	{
		LoadNickname();
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	}
}

void AWTPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION(AWTPlayerState, PlayerName, COND_Dynamic);
	DOREPLIFETIME(AWTPlayerState, Team);
	DOREPLIFETIME(AWTPlayerState, PlayerIndex);
	DOREPLIFETIME(AWTPlayerState, Character);
	DOREPLIFETIME(AWTPlayerState, CharacterConfirmedFlag);
	DOREPLIFETIME_CONDITION(AWTPlayerState, ResultInfo, COND_Dynamic);
	
}

void AWTPlayerState::GetReplicatedCustomConditionState(FCustomPropertyConditionState& OutActiveState) const
{
	Super::GetReplicatedCustomConditionState(OutActiveState);
	DOREPDYNAMICCONDITION_INITCONDITION_FAST(AWTPlayerState, PlayerName, COND_SkipOwner);
	DOREPDYNAMICCONDITION_INITCONDITION_FAST(AWTPlayerState, ResultInfo, COND_Never);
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

void AWTPlayerState::OnRep_PlayerNickName()
{
	AWTCharacterBase* WTCharacter = Cast<AWTCharacterBase>(GetPawn());
	if (WTCharacter)
	{
		WTCharacter->SetOverlayBarNickName(PlayerName);
	}
}

void AWTPlayerState::LoadNickname()
{	
	APlayerController* MyPC = Cast<APlayerController>(GetOwner());
	if (!MyPC || !MyPC->IsLocalController())
	{	// 다른 플레이어의 닉네임은 건드리지 않도록 함. 
		return;
	}

	if (UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
	{
		USaveGame* LoadedGame = UGameplayStatics::LoadGameFromSlot(TEXT("WTLocalSave"), 0);

		UWTSaveInfo* WTSave = Cast<UWTSaveInfo>(LoadedGame);
		if (WTSave)
		{
			PlayerName = WTSave->PlayerName;
			ServerRPCSetPlayerNickname(PlayerName);
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("SaveGame Doesn't exist"));
		int32 RandInt = FMath::RandRange(333, 666);
		PlayerName = FString::Printf(TEXT("Player%d"), RandInt);
	}

	UE_LOG(LogTemp, Log, TEXT("PlayerName : %s"), *PlayerName);
}

void AWTPlayerState::ServerRPCSetPlayerNickname_Implementation(const FString& InName)
{
	PlayerName = InName;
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
}

void AWTPlayerState::OnRep_CharacterType()
{
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PC);
	if (WTController && PC->IsLocalController())
	{
		WTController->SetTopBarImage();
	}
}

TMultiMap<uint8, TPair<ECharacterType, FString>> AWTPlayerState::GetTeamCharNickMap()
{
	TMultiMap<uint8, TPair<ECharacterType, FString>> Result;

	if (!GetWorld())
	{
		return Result;
	}

	for (AWTPlayerState* WTPS : TActorRange<AWTPlayerState>(GetWorld()))
	{
		TPair<ECharacterType, FString> PlayerInfoPair(WTPS->Character, WTPS->PlayerName);
		Result.Add(WTPS->Team, PlayerInfoPair);
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s - %d, %d"), Log_GetFuncName, WTPS->Team, WTPS->Character);
	}

	return Result;
}

TMultiMap<uint8, ECharacterType> AWTPlayerState::GetTeamCharPairMap()
{
	TMultiMap<uint8, ECharacterType> Result;

	if (!GetWorld())
	{
		return Result;
	}

	for (AWTPlayerState* WTPS : TActorRange<AWTPlayerState>(GetWorld()))
	{
		Result.Add(WTPS->Team, WTPS->Character);
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s - %d, %d"), Log_GetFuncName, WTPS->Team, WTPS->Character);
	}

	return Result;
}

void AWTPlayerState::SetPlayResult()
{
	if (!GetWorld())
	{
		return;
	}

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	AWTPlayerController* WTController = Cast<AWTPlayerController>(PC);
	if (!WTController)
	{
		return;
	}

	for (AWTPlayerState* WTPS : TActorRange<AWTPlayerState>(GetWorld()))
	{
		if (WTPS == this)
		{
			continue;
		}
		WTController->WTBattleResultWidget->SetOtherPlayerResult(WTPS->Team, WTPS->Character, WTPS->PlayerName, WTPS->ResultInfo.KillCount, WTPS->ResultInfo.DeathCount, WTPS->ResultInfo.DamageAmount);
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s - Team: %d, Character: %d, Kill: %d, Death: %d, Damage: %d"), Log_GetFuncName, WTPS->Team, WTPS->Character, WTPS->ResultInfo.KillCount, WTPS->ResultInfo.DeathCount, WTPS->ResultInfo.DamageAmount);
	}
}

void AWTPlayerState::OnRep_CharacterConfirmedFlag()
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PC);
	if (WTController && PC->IsLocalController())
	{
		WTController->UpdateSelectCharacterConfirmedImage(this);
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	}
}

void AWTPlayerState::SetPlayInfoRepCondition()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);

	//ResultInfo.DamageAmount = 100;	// 테스트용
	
	DOREPDYNAMICCONDITION_SETCONDITION_FAST(AWTPlayerState, ResultInfo, COND_None);
}

void AWTPlayerState::OnRep_ResultInfo()
{
	//PlayerName = FString::Printf(TEXT("Player%d"), PlayerIndex);	// 임시
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	AWTPlayerController* WTController = Cast<AWTPlayerController>(PC);
	if (!WTController)
	{
		return;
	}

	if (GetPlayerController())
	{
		WTController->WTBattleResultWidget->SetMyResult(PlayerName, ResultInfo.KillCount, ResultInfo.DeathCount, ResultInfo.DamageAmount);
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s - Local"), Log_GetFuncName);
	}
	else
	{
		WTController->WTBattleResultWidget->SetOtherPlayerResult(Team, Character, PlayerName, ResultInfo.KillCount, ResultInfo.DeathCount, ResultInfo.DamageAmount);
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s - Team: %d, Character: %d, Kill: %d, Death: %d, Damage: %d"), Log_GetFuncName, Team, Character, ResultInfo.KillCount, ResultInfo.DeathCount, ResultInfo.DamageAmount);
	}
}
