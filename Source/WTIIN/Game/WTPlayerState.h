 // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Interface/WTPlayerStateInterface.h"
#include "WTEnum.h"
#include "WTPlayerState.generated.h"

DECLARE_DELEGATE_OneParam(FOnPlayerCharacterChanged, const ECharacterType& /*SelectedCharacter*/);

/**
 * 
 */
UCLASS()
class WTIIN_API AWTPlayerState : public APlayerState, public IWTPlayerStateInterface
{
	GENERATED_BODY()

public:
	AWTPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray< FLifetimeProperty >& OutLifetimeProps) const override;
	
	virtual uint8 GetTeam() const override{ return Team; }
	virtual void SetTeam(uint8 NewTeam) override
	{ 
		Team = NewTeam;

		OnRep_Team();
	}
	virtual void SetCharacterConfirmedFlag() override;
	virtual ECharacterType GetCharacterType() override;

// Team Section
private:
	UPROPERTY(ReplicatedUsing = OnRep_Team)
	uint8 Team : 1;

	UFUNCTION()
	void OnRep_Team();
	void SetupWithTeamInfo();

// Character Section
public:
	UPROPERTY(ReplicatedUsing = OnRep_CharacterType)
	ECharacterType Character;

	UFUNCTION()
	void OnRep_CharacterType();

	UPROPERTY(ReplicatedUsing = OnRep_CharacterConfirmedFlag)
	uint8 CharacterConfirmedFlag : 1;

	UFUNCTION()
	void OnRep_CharacterConfirmedFlag();

	FOnPlayerCharacterChanged OnCharacterChanged;
};
