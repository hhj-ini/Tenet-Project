// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "WTLocalPlayerSaveSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTLocalPlayerSaveSubsystem : public ULocalPlayerSubsystem
{
	GENERATED_BODY()
	
public:
	void SavePlayerName(const FString& Name);
	FString LoadPlayerName();
	
};
