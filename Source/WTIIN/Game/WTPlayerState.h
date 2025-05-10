 // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Interface/WTPlayerStateInterface.h"
#include "WTPlayerState.generated.h"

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
	
	virtual bool GetTeam() const override{ return Team; }
	virtual void SetTeam(bool NewTeam) override
	{ 
		Team = NewTeam;

		OnRep_Team();
	}

	
private:
	UPROPERTY(ReplicatedUsing = OnRep_Team)
	bool Team;

	UFUNCTION()
	void OnRep_Team();
	void SetupWithTeamInfo();
};
