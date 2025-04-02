// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameMode.h"
#include "WTGameMode.h"
#include "Game/WTGameState.h"

// Ranged-for
#include "EngineUtils.h"

// Player Start 저장 위함
#include "Game/WTPlayerStart.h"
#include "Interface/WTPlayerStateInterface.h"
#include "Game/WTPlayerState.h"

AWTGameMode::AWTGameMode()
{
	//static ConstructorHelpers::FClassFinder<APawn> ThirdPersonClassRef(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter.BP_ThirdPersonCharacter_C"));
	//if (ThirdPersonClassRef.Class)
	//{
	//	DefaultPawnClass = ThirdPersonClassRef.Class;
	//}
	// DefaultPawnClass

	static ConstructorHelpers::FClassFinder<APawn> DefaultPawnClassRef(TEXT("/Game/WTIIN/Blueprint/Character/BP_WTCharacterPlayer.BP_WTCharacterPlayer_C"));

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
	PlayerStateClass = AWTPlayerState::StaticClass();

}

void AWTGameMode::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	GetWorldTimerManager().SetTimer(InGameTimerHandle, this, &AWTGameMode::GameTimerUpdate, 1.0f, true);
}

void AWTGameMode::BeginPlay()
{
	Super::BeginPlay();
}

void AWTGameMode::GameTimerUpdate()
{
	AWTGameState* const WTGameState = Cast<AWTGameState>(GameState);

	if (WTGameState && WTGameState->GetRemainingTime() > 0)
	{
		WTGameState->RemainingTime -= 1.0f;

		if (WTGameState->RemainingTime <= 0.0f)
		{
			GetWorldTimerManager().ClearTimer(InGameTimerHandle);
			WTGameState->RemainingTime = 0.0f;
		}
	}
}

void AWTGameMode::OnPlayerKilled(AController* KillerController, AController* DeadController, APawn* KillerCharacter)
{
	UE_LOG(LogTemp, Log, TEXT("OnPlayerKilled"));
	// 팀 킬수 스코어 관리

	AWTGameState* WTGameState = Cast<AWTGameState>(GameState);

	if (WTGameState)
	{
		AWTPlayerState* KillerState = Cast<AWTPlayerState>(KillerController->GetPlayerState<APlayerState>());
		const uint8 KillerTeam = KillerState->GetTeam();
		WTGameState->TeamScore[KillerTeam]++;
	}
}

void AWTGameMode::StartPlay()
{
	Super::StartPlay();

	for (AWTPlayerStart* PlayerStart : TActorRange<AWTPlayerStart>(GetWorld()))
	{
		if (PlayerStart->Team == 0)
		{
			RedTeamStartArray.Add(PlayerStart);
		} 
		else
		{
			BlueTeamStartArray.Add(PlayerStart);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("RedTeamStart : %d / BlueTeamStart : %d"), RedTeamStartArray.Num(), BlueTeamStartArray.Num());
}

FTransform AWTGameMode::GetPlayerStartTransform(APlayerState* InPlayerState) const
{
	IWTPlayerStateInterface* WTGameState = Cast<IWTPlayerStateInterface>(InPlayerState);
	
	if (WTGameState->GetTeam() == 0)	// Red Team
	{
		int32 RandIndex = FMath::RandRange(0, RedTeamStartArray.Num() - 1);
		return RedTeamStartArray[RandIndex]->GetActorTransform();
	}
	else
	{
		int32 RandIndex = FMath::RandRange(0, BlueTeamStartArray.Num() - 1);
		return BlueTeamStartArray[RandIndex]->GetActorTransform();
	}
}


 