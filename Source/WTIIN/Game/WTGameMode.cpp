// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameMode.h"
#include "WTGameMode.h"
#include "Blueprint/UserWidget.h"
#include "UI/WTTopBar.h"
#include "Game/WTGameState.h"

AWTGameMode::AWTGameMode()
{
	//static ConstructorHelpers::FClassFinder<APawn> ThirdPersonClassRef(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter.BP_ThirdPersonCharacter_C"));
	//if (ThirdPersonClassRef.Class)
	//{
	//	DefaultPawnClass = ThirdPersonClassRef.Class;
	//}
	// DefaultPawnClass

	static ConstructorHelpers::FClassFinder<APawn> DefaultPawnClassRef(TEXT("/Script/Engine.Blueprint'/Game/WTIIN/Blueprint/BP_WTCharacterPlayer.BP_WTCharacterPlayer_C'"));
	if (DefaultPawnClassRef.Class)
	{
		DefaultPawnClass = DefaultPawnClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerClassRef(TEXT("/Script/WTIIN.WTPlayerController"));
	if (PlayerControllerClassRef.Class)
	{
		PlayerControllerClass = PlayerControllerClassRef.Class;
	}

	GameStateClass = AWTGameState::StaticClass();

}

void AWTGameMode::BeginPlay()
{
	Super::BeginPlay();
}


 