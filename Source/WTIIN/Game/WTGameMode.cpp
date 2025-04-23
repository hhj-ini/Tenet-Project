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

// 캐릭터 전역 배열을 만들기 위함
#include "Character/WTCharacterBase.h"
#include "CharacterPlayable/WTCharacterSig.h"
#include "CharacterPlayable/WTCharacterSley.h"
#include "CharacterPlayable/WTCharacterTabi.h"
#include "CharacterPlayable/WTCharacterRico.h"
#include "CharacterPlayable/WTCharacterDescent.h"
#include "CharacterPlayable/WTCharacterForce.h"
#include "CharacterPlayable/WTCharacterMad.h"
#include "Player/WTPlayerController.h"

// BP_GameInstance 연동
#include "Game/WTGameInstance.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/SoftObjectPtr.h"

TArray<TSubclassOf<AWTCharacterBase>> AvailableCharacterClasses = {
	AWTCharacterSig::StaticClass(),   // 1번
	AWTCharacterSley::StaticClass(),   // 2번
	AWTCharacterTabi::StaticClass(),   // 3번
	AWTCharacterRico::StaticClass(),   // 4번
	AWTCharacterDescent::StaticClass(),// 5번
	AWTCharacterForce::StaticClass(),  // 6번
	AWTCharacterMad::StaticClass()     // 7번
};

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

UClass* AWTGameMode::GetDefaultPawnClassForController(AController* Controller)
{
	// 1) 기본 동작
	UClass* Chosen = Super::GetDefaultPawnClassForController(Controller);

	// 2) GameInstance에서 SelectedCharacter 읽기
	if (UWTGameInstance* GI = Cast<UWTGameInstance>(GetGameInstance()))
	{
		if (GI->SelectedCharacter)  // 블루프린트에서 설정된 클래스가 있다면
		{
			Chosen = GI->SelectedCharacter;
		}
	}

	return Chosen;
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

void AWTGameMode::RestartPlayer(AController* NewPlayer)
{
	if (NewPlayer)
	{
		// 기존 Pawn이 있다면 제거합니다. 
		if (APawn* OldPawn = NewPlayer->GetPawn()) 
		{ 
			OldPawn->Destroy(); 
		}

		// 1) 우선 GameInstance에 저장된 SelectedCharacter 확인
		TSubclassOf<APawn> PawnClassToSpawn = nullptr;
		if (UWTGameInstance* GI = Cast<UWTGameInstance>(GetGameInstance()))
		{
			if (GI->SelectedCharacter)
			{
				PawnClassToSpawn = GI->SelectedCharacter;
			}
			else 
			{
				UE_LOG(LogTemp, Warning, TEXT("SelectedCharacter is nullptr"));
			}
		}

		// 플레이어 컨트롤러에서 선택된 캐릭터 인덱스와 팀 정보를 읽어옴
		AWTPlayerController* PC = Cast<AWTPlayerController>(NewPlayer);
		//int32 DesiredIndex = 1;
		//if (PC)
		//{
		//	DesiredIndex = PC->DesiredCharacterIndex;
		//}

		//// 선택된 캐릭터 인덱스에 해당하는 Pawn 클래스를 선택
		//TSubclassOf<APawn> PawnClassToSpawn = AvailableCharacterClasses.IsValidIndex(DesiredIndex - 1) ?
		//	AvailableCharacterClasses[DesiredIndex - 1] : DefaultPawnClass;

		// 2) SelectedCharacter가 없으면, 기존 DesiredCharacterIndex 기반 분기
		if (!PawnClassToSpawn)
		{
			// 플레이어 컨트롤러에서 인덱스 읽기
			int32 DesiredIndex = 1;
			if (PC)
			{
				DesiredIndex = PC->DesiredCharacterIndex;
			}

			PawnClassToSpawn = AvailableCharacterClasses.IsValidIndex(DesiredIndex - 1)
				? AvailableCharacterClasses[DesiredIndex - 1]
				: DefaultPawnClass;
		}


		UE_LOG(LogTemp, Warning, TEXT("Restarting player with Pawn class: %s"), *PawnClassToSpawn->GetName());

		// 적절한 PlayerStart을 선택
		AActor* StartSpot = ChoosePlayerStart(NewPlayer);
		if (!StartSpot)
		{
			UE_LOG(LogTemp, Warning, TEXT("RestartPlayer: No PlayerStart found"));
			return;
		}
		FTransform SpawnTransform = StartSpot->GetActorTransform();
		APawn* NewPawn = GetWorld()->SpawnActor<APawn>(PawnClassToSpawn, SpawnTransform);
		if (NewPawn)
		{
			NewPlayer->Possess(NewPawn);

			// 새 Pawn의 PlayerState에 DesiredTeam 값을 적용
			if (PC && PC->PlayerState)
			{
				if (AWTPlayerState* WTPS = Cast<AWTPlayerState>(PC->PlayerState))
				{
					WTPS->SetTeam(PC->DesiredTeam);
					UE_LOG(LogTemp, Log, TEXT("Team: %d"), PC->DesiredTeam);
					
				}
			}
		}
	}
}