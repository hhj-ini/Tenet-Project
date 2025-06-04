// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WTEnum.h"
#include "WTPlayerStateInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UWTPlayerStateInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class WTIIN_API IWTPlayerStateInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual uint8 GetTeam() const = 0;
	virtual void SetTeam(uint8 NewTeam) = 0;
	virtual void SetPlayerIndex(uint8 InNewIndex) = 0;
	virtual uint8 GetPlayerIndex() const = 0;
	virtual void SetCharacterConfirmedFlag() = 0;
	virtual ECharacterType GetCharacterType() const = 0;
};
