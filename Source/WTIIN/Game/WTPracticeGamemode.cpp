
// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTPracticeGamemode.h"
#include "WTPracticeGamemode.h"
#include "Player/WTPracticeController.h"
#include "Character/WTTutorialEnemyCharacter.h"
#include "WTPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"
#include "Actor/WTBGMManager.h"

#include "CharacterPlayable/WTCharacterRico.h"
#include "CharacterPlayable/WTCharacterSley.h"
#include "CharacterPlayable/WTCharacterDescent.h"
#include "CharacterPlayable/WTCharacterMad.h"
#include "CharacterPlayable/WTCharacterTabi.h"
#include "CharacterPlayable/WTCharacterSig.h"
#include "CharacterPlayable/WTCharacterForce.h"


AWTPracticeGamemode::AWTPracticeGamemode()
{
	DefaultPawnClass = AWTCharacterRico::StaticClass();

	PlayerControllerClass = AWTPracticeController::StaticClass();

	PlayerStateClass = AWTPlayerState::StaticClass();
}

void AWTPracticeGamemode::ChangeCharacter(ECharacterType Type)
{
	// RestartPlayer(GetWorld()->GetFirstPlayerController(), Type);

	SetPlayerSelectedCharacter(GetWorld()->GetFirstPlayerController(), Type);
}

void AWTPracticeGamemode::BeginPlay()
{
	Super::BeginPlay();

	// BGMManger 스폰
	AWTBGMManager* BGMManager = GetWorld()->SpawnActor<AWTBGMManager>(AWTBGMManager::StaticClass(), FTransform::Identity);
	if (BGMManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("BGMManager Spawned"));
	}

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



TSubclassOf<APawn> AWTPracticeGamemode::GetPawnClassToSpawn(ECharacterType Type)
{
	switch (Type)
	{
	case ECharacterType::Descent:	return AWTCharacterDescent::StaticClass();
		break;
	case ECharacterType::Rico:		return AWTCharacterRico::StaticClass();
		break;
	case ECharacterType::Force:		return AWTCharacterForce::StaticClass();
		break;
	case ECharacterType::Mad:		return AWTCharacterMad::StaticClass();
		break;
	case ECharacterType::Sley:		return AWTCharacterSley::StaticClass();
		break;
	case ECharacterType::Sig:		return AWTCharacterSig::StaticClass();
		break;
	case ECharacterType::Tabi:		return AWTCharacterTabi::StaticClass();
		break;
	default:
		break;
	}
	return nullptr;
}

FTransform AWTPracticeGamemode::FindPlayerStartTransform()
{
	TArray<AActor*> FoundActors;

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), FoundActors);
	if (FoundActors.Num() > 0)
	{
		APlayerStart* FirstPlayerStart = Cast<APlayerStart>(FoundActors[0]);
		if (FirstPlayerStart)
		{
			return FirstPlayerStart->GetActorTransform();
		}
	}

	return FTransform();
}

void AWTPracticeGamemode::SetPlayerSelectedCharacter(AController* NewPlayer, ECharacterType CharacterType)
{
	if (NewPlayer)
	{
		APawn* OldPawn = NewPlayer->GetPawn();
		// 기존 Pawn이 있다면 제거합니다. 
		if (OldPawn)
		{
			OldPawn->Destroy();
		}

		APlayerController* PC = Cast<APlayerController>(NewPlayer);
		AWTPlayerState* WTPS = Cast<AWTPlayerState>(PC->GetPlayerState<APlayerState>());
		uint8 Type = static_cast<uint8>(WTPS->Character);
		TSubclassOf<APawn> PawnClassToSpawn = GetPawnClassToSpawn(CharacterType);

		UE_LOG(LogTemp, Warning, TEXT("Restarting player with Pawn class: %s"), *PawnClassToSpawn->GetName());

		uint8 NewTeam = WTPS->GetTeam();
		FTransform SpawnTransform = FindPlayerStartTransform();	// 이쪽에서 제대로된 트랜스폼 받아오지 못함. 수정필요
		APawn* NewPawn = GetWorld()->SpawnActor<APawn>(PawnClassToSpawn, SpawnTransform);
		if (NewPawn)
		{
			NewPlayer->Possess(NewPawn);
		}

		// 새로운 Pawn을 상속받은 이후에 기존 Pawn 제거.
		if (OldPawn)
		{
			OldPawn->Destroy();
		}
	}

	AWTPracticeController* WTPC = Cast<AWTPracticeController>(NewPlayer);
	WTPC->RotateCamera();
	// 리와인드 도중 캐릭터 변경했을 때의 문제 방지
	WTPC->SetAttackWidgetInput(true);
	WTPC->SetSkillWidgetInput(true);
	WTPC->SetMoveWidgetInput(true);
}