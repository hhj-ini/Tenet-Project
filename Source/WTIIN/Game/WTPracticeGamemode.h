// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WTEnum.h"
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
	
	void ChangeCharacter(ECharacterType Type);

protected:
	virtual void BeginPlay() override;

	// void RestartPlayer(AController* Controller, ECharacterType Type);

	TSubclassOf<APawn> GetPawnClassToSpawn(ECharacterType Type);

	FTransform FindPlayerStartTransform();

	void SetPlayerSelectedCharacter(AController* NewPlayer, ECharacterType CharacterType);
};
