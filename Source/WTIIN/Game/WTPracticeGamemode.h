// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WTPracticeGamemode.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTPracticeGamemode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AWTPracticeGamemode();
	
	void ChangeCharacter();

protected:
	virtual void BeginPlay() override;

};
