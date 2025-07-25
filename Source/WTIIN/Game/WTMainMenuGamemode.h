// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WTMainMenuGamemode.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTMainMenuGamemode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AWTMainMenuGamemode();
	
	virtual void BeginPlay() override;
};
