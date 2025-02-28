// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"
#include "UI/WTHUDWidget.h"
#include "Character/WTCharacterPlayer.h"
#include "UI/WTAttackButton.h"

AWTPlayerController::AWTPlayerController()
{
	static ConstructorHelpers::FClassFinder<UWTHUDWidget> WTHUDWidgetRef(TEXT("/Game/WTIIN/UI/WBP_WTHUD.WBP_WTHUD_C"));
	if (WTHUDWidgetRef.Class)
	{
		WTHUDWidgetClass = WTHUDWidgetRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTAttackButton> AttackButtonWidgetRef(TEXT("/Game/WTIIN/UI/WBP_AttackButton.WBP_AttackButton_C"));
	if (AttackButtonWidgetRef.Class)
	{
		AttackButtonClass = AttackButtonWidgetRef.Class;
	}
}

void AWTPlayerController::Attack()
{
	APawn* ControlledPawn = GetPawn();
	
	if (ControlledPawn)
	{
		AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
		if (WTCharacter)
		{
			WTCharacter->Attack();
		}
	}
}

void AWTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		FInputModeGameOnly GameOnlyInputMode;
		SetInputMode(GameOnlyInputMode);

		WTHUDWidget = CreateWidget<UWTHUDWidget>(this, WTHUDWidgetClass);
		if (WTHUDWidget)
		{
			WTHUDWidget->AddToViewport();
		}

		AttackButtonWidget = CreateWidget<UWTAttackButton>(this, AttackButtonClass);
		if (AttackButtonWidget)
		{
			AttackButtonWidget->AddToViewport();
		}
	}

	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	SetInputMode(InputMode);
	
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
}
