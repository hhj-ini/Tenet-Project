// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTMainMenuController.h"
#include "Kismet/GameplayStatics.h"

void AWTMainMenuController::BeginPlay()
{
	if (!IsLocalController()) return;

	SetShowMouseCursor(true);

	if (UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
	{
		USaveGame* LoadedGame = UGameplayStatics::LoadGameFromSlot(TEXT("WTLocalSave"), 0);
	}
}
