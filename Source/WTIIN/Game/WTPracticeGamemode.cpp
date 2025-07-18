// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTPracticeGamemode.h"
#include "WTPracticeGamemode.h"
#include "CharacterPlayable/WTCharacterRico.h"
#include "CharacterPlayable/WTCharacterSley.h"
#include "Player/WTPracticeController.h"
#include "WTPlayerState.h"
#include "Character/WTTutorialEnemyCharacter.h"


AWTPracticeGamemode::AWTPracticeGamemode()
{
	DefaultPawnClass = AWTCharacterRico::StaticClass();

	PlayerControllerClass = AWTPracticeController::StaticClass();

	PlayerStateClass = AWTPlayerState::StaticClass();
}

void AWTPracticeGamemode::ChangeCharacter()
{
}

void AWTPracticeGamemode::BeginPlay()
{
	Super::BeginPlay();

	FVector Location = FVector(800.f, 0.f, 132.f);
	AWTTutorialEnemyCharacter* Enemy = GetWorld()->SpawnActor<AWTTutorialEnemyCharacter>(AWTTutorialEnemyCharacter::StaticClass(), Location, FRotator::ZeroRotator);
	if (Enemy)
	{
		Enemy->SetPracticeMode(true);

		UE_LOG(LogTemp, Warning, TEXT("Tutorial Enemy Spawned"));

		APlayerState* NewPlayerState = GetWorld()->SpawnActor<AWTPlayerState>(AWTPlayerState::StaticClass());
		if (NewPlayerState)
		{
			Enemy->SetPlayerState(NewPlayerState);
			AWTPlayerState* WTPS = Cast<AWTPlayerState>(Enemy->GetPlayerState<AWTPlayerState>());
			if (WTPS)
			{
				WTPS->SetTeam(1);
				UE_LOG(LogTemp, Log, TEXT("Tutorial Enemy SetTeam"));
			}
		}
	}
}
