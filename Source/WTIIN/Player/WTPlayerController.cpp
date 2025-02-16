// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"

void AWTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	FInputModeGameOnly GameOnlyInputMode;
	SetInputMode(GameOnlyInputMode);

	// 민서 추가
	// bShowMouseCursor = true;
}
