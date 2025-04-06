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

	virtual uint8 GetTeam() const override{ return Team; }
	virtual uint8 SetTeam(uint8 NewTeam)
	{ 
		Team = NewTeam;
		return Team;
	}

	
private:
	uint8 Team : 1;
};
