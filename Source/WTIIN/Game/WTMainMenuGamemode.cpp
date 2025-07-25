// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTMainMenuGamemode.h"
#include "Player/WTMainMenuController.h"
#include "Game/WTPlayerState.h"
#include "Actor/WTBGMManager.h"

AWTMainMenuGamemode::AWTMainMenuGamemode()
{
	PlayerControllerClass = AWTMainMenuController::StaticClass();

	PlayerStateClass = AWTPlayerState::StaticClass();
}

void AWTMainMenuGamemode::BeginPlay()
{
	Super::BeginPlay();

	// BGMManger 스폰
	AWTBGMManager* BGMManager = GetWorld()->SpawnActor<AWTBGMManager>(AWTBGMManager::StaticClass(), FTransform::Identity);
	if (BGMManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("BGMManager Spawned"));
	}
}
