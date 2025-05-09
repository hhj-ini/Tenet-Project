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

// 임시
#include "Actor/WTBreakableBlockActor.h"
#include "Kismet/GameplayStatics.h"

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

void AWTGameMode::BeginPlay()
{
	Super::BeginPlay();

	// 임시
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWTBreakableBlockActor::StaticClass(), FoundActors);

	AWTBreakableBlockActor::InvalidActors.Empty();
	for (AActor* Actor : FoundActors)
	{
		if (AWTBreakableBlockActor* Breakable = Cast<AWTBreakableBlockActor>(Actor))
		{
			AWTBreakableBlockActor::InvalidActors.Add(Breakable);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("[GameMode] Registered %d valid breakable block actors."), FoundActors.Num());
}

void AWTGameMode::OnPlayerKilled(AController* KillerController, AController* DeadController, APawn* KillerCharacter)
{
	UE_LOG(LogTemp, Log, TEXT("OnPlayerKilled"));
	// 팀 킬수 스코어 관리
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


 