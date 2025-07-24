 // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Interface/WTPlayerStateInterface.h"
#include "WTEnum.h"
#include "WTPlayerState.generated.h"


USTRUCT()
struct FPlayerResult
{
	GENERATED_BODY()

	UPROPERTY()
	uint8 KillCount;

	UPROPERTY()
	uint8 DeathCount;

	UPROPERTY()
	uint16 DamageAmount;

	FPlayerResult()
		: KillCount(0)
		, DeathCount(0)
		, DamageAmount(0)
	{}
};

/**
 * 
 */
UCLASS()
class WTIIN_API AWTPlayerState : public APlayerState, public IWTPlayerStateInterface
{
	GENERATED_BODY()

public:
	AWTPlayerState();
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;
	virtual void GetReplicatedCustomConditionState(FCustomPropertyConditionState& OutActiveState) const override;

// Info Section
public:
	virtual uint8 GetTeam() const override { return Team; }
	virtual void SetTeam(uint8 NewTeam) override
	{
		Team = NewTeam;

		OnRep_Team();
	}
	virtual void SetCharacterConfirmedFlag() override;
	virtual ECharacterType GetCharacterType() const override;
	virtual void SetPlayerIndex(uint8 InNewIndex) override;
	virtual uint8 GetPlayerIndex() const override;

// Nickname Section
public:
	UPROPERTY(ReplicatedUsing = OnRep_PlayerNickName)
	FString PlayerName;

	UFUNCTION()
	void OnRep_PlayerNickName();

	void SetPlayerName(const FString& InName) { PlayerName = InName; }
	FString GetPlayerName() const { return PlayerName; }

private:
	void LoadNickname();

	UFUNCTION(Server, Reliable)
	void ServerRPCSetPlayerNickname(const FString& InName);

// Team Section
private:
	UPROPERTY(ReplicatedUsing = OnRep_Team)
	uint8 Team : 1;

	UPROPERTY(Replicated)
	uint8 PlayerIndex;	

	UFUNCTION()
	void OnRep_Team();
	void SetupWithTeamInfo();

// Character Section
public:
	UPROPERTY(ReplicatedUsing = OnRep_CharacterType)
	ECharacterType Character;

	UFUNCTION()
	void OnRep_CharacterType();

	TMultiMap<uint8, TPair<ECharacterType, FString>> GetTeamCharNickMap();
	TMultiMap<uint8, ECharacterType> GetTeamCharPairMap();

	void SetPlayResult();

private:
	UPROPERTY(ReplicatedUsing = OnRep_CharacterConfirmedFlag)
	uint8 CharacterConfirmedFlag : 1;

	UFUNCTION()
	void OnRep_CharacterConfirmedFlag();

// Play Info Section
public:
	void SetPlayInfoRepCondition();

	UPROPERTY(ReplicatedUsing = OnRep_ResultInfo)
	FPlayerResult ResultInfo;

private:
	UFUNCTION()
	void OnRep_ResultInfo();
};
