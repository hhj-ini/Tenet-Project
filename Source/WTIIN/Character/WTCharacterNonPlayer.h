// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterBase.h"
#include "WTCharacterNonPlayer.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterNonPlayer : public AWTCharacterBase
{
	GENERATED_BODY()
	
public:
	AWTCharacterNonPlayer();

	// RespawnCircle이 소멸되면 호출될 함수
	UFUNCTION()
	void RespawnAtLocation();

	// PostInitializeComponents를 오버라이드하여 델리게이트 재바인딩
	virtual void PostInitializeComponents() override;

protected:
	void SetDead() override;

// Respawn Replication Section
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCRespawnNPC(AWTCharacterNonPlayer* CharacterToPlay);
private:
	FVector SavedDeadLocation;
	
};
