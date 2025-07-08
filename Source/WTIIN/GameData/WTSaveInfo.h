// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "WTSaveInfo.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTSaveInfo : public USaveGame
{
	GENERATED_BODY()
	
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	FString PlayerName;
};
