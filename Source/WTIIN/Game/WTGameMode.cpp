// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTGameMode.h"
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

#include "WTEnum.h"
// 임시
#include "Actor/WTBreakableBlockActor.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Actor/WTBGMManager.h"

#include "WTIIN.h"
#include "WTIINNetwork.h"

// 순서 수정 금지
TArray<TSubclassOf<AWTCharacterBase>> AvailableCharacterClasses = {
	AWTCharacterDescent::StaticClass(),// 1번
	AWTCharacterRico::StaticClass(),   // 2번
	AWTCharacterMad::StaticClass(),    // 3번
	AWTCharacterSley::StaticClass(),   // 4번
	AWTCharacterSig::StaticClass(),    // 5번
	AWTCharacterTabi::StaticClass(),   // 6번	
	AWTCharacterForce::StaticClass(),  // 7번
};

AWTGameMode::AWTGameMode()
{
	DefaultPawnClass = AWTCharacterTabi::StaticClass();

	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerClassRef(TEXT("/Script/WTIIN.WTPlayerController"));
	if (PlayerControllerClassRef.Class)
	{
		PlayerControllerClass = PlayerControllerClassRef.Class;
	}

	GameStateClass = AWTGameState::StaticClass();
	PlayerStateClass = AWTPlayerState::StaticClass();

	CharacterCount = 0;
}

void AWTGameMode::BeginPlay()
{
	Super::BeginPlay();

	// BGMManger 스폰
	AWTBGMManager* BGMManager = GetWorld()->SpawnActor<AWTBGMManager>(AWTBGMManager::StaticClass(), FTransform::Identity);
	if (BGMManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("BGMManager Spawned"));
	}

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

#if WITH_EDITOR
	GetWorldTimerManager().SetTimer(SelectTimerHandle, this, &AWTGameMode::SelectTimerUpdate, 1.0f, true);
	// 에디터 환경에서만 타이머 바로 실행. 
#endif
}

void AWTGameMode::GameTimerUpdate()
{
	AWTGameState* const WTGameState = Cast<AWTGameState>(GameState);

	if (WTGameState && WTGameState->RemainingTime > 0)
	{
		WTGameState->RemainingTime -= 1.0f;

		if (WTGameState->RemainingTime <= 0.0f)
		{	// 게임 종료
			GameOver(WTGameState);
		}
	}
}

void AWTGameMode::HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer)
{	// 새로운 플레이어가 들어올 때 호출됨. 
	Super::HandleStartingNewPlayer_Implementation(NewPlayer);

	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	
	IWTPlayerStateInterface* WTPS = Cast<IWTPlayerStateInterface>(NewPlayer->GetPlayerState<AWTPlayerState>());
	if (WTPS)
	{
		WTPS->SetTeam(CharacterCount / 3);
		WTPS->SetPlayerIndex(CharacterCount);
	}

	AWTPlayerController* WTPC = Cast<AWTPlayerController>(NewPlayer);
	if (WTPC)
	{
		WTPC->DesiredCharacterIndex = CharacterCount + 1;
	}
	
	RestartPlayer(NewPlayer);
	FTransform StartTransform;
	if (RedTeamStartArray.IsEmpty() || BlueTeamStartArray.IsEmpty())
	{
		return;
	}
	if (CharacterCount < 3)	// 초기에 red 팀으로 설정됨
	{
		StartTransform = RedTeamStartArray[CharacterCount % 3].Get()->GetTransform();
		// 플레이어가 3명이고, 플레이어 스타트가 3개일 경우를 가정하고 접근중임.
		// 만일 그렇지 않다면 nullptr 접근 오류 날 것! 주의 
	}
	else
	{
		StartTransform = BlueTeamStartArray[CharacterCount % 3].Get()->GetTransform();
	}

	NewPlayer->GetPawn()->SetActorTransform(StartTransform);
	UE_LOG(LogTemp, Log, TEXT("Character Count : %d"), CharacterCount);
	++CharacterCount;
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

void AWTGameMode::SelectTimerUpdate()
{
	AWTGameState* const WTGameState = Cast<AWTGameState>(GameState);
	if (!WTGameState)
	{
		return;
	}

	if (WTGameState->SelectCharacterRemainingTime > 0)
	{
		WTGameState->SelectCharacterRemainingTime -= 1.0f;
	}

	if (WTGameState->SelectCharacterRemainingTime <= 0.0f)
	{
		GetWorldTimerManager().ClearTimer(SelectTimerHandle);
		WTGameState->SelectCharacterRemainingTime = 0.0f;

		SelectRandomCharacter();

		FTimerHandle StartTimerHandle;

		GetWorldTimerManager().SetTimer(StartTimerHandle, FTimerDelegate::CreateLambda([this]
			{	// 3초 뒤에 게임 시작
				GetWorldTimerManager().SetTimer(InGameTimerHandle, this, &AWTGameMode::GameTimerUpdate, 1.0f, true);
			}), 3.0f, false);

		// 선택한 캐릭터 동기화

		for (APlayerState* PS : WTGameState->PlayerArray)
		{
			SetPlayerSelectedCharacter(PS->GetPlayerController());
		}
	}
}

void AWTGameMode::GameOver(AWTGameState* InGameState)
{
	GetWorldTimerManager().ClearTimer(InGameTimerHandle);
	InGameState->RemainingTime = 0.0f;

	for (AWTPlayerState* WTPS : TActorRange<AWTPlayerState>(GetWorld()))
	{
		WTPS->SetPlayInfoRepCondition();
	}

	for (AWTPlayerController* WTPC : TActorRange<AWTPlayerController>(GetWorld()))
	{
		APawn* Pawn = WTPC->GetPawn();
		ACharacter* Char = Cast<ACharacter>(Pawn);
		if (Char && Char->GetCharacterMovement())
		{
			Char->GetCharacterMovement()->StopMovementImmediately();
			Char->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);
		}
	}

}

void AWTGameMode::SelectRandomCharacter()
{
	// 캐릭터를 선택하지 않은 플레이어들 랜덤 선택 처리
	AWTGameState* const WTGameState = Cast<AWTGameState>(GameState);

	UE_LOG(LogWTNetwork, Log, TEXT("================RedSelectRandomCharacter================"));
	TArray<ECharacterType> RedSelectableCharacters{};
	for (uint8 i = 0; i < 7; ++i)
	{
		if (!(WTGameState->RedButtonState & (1 << i)))
		{
			ECharacterType Type = static_cast<ECharacterType>(1 << i);
			RedSelectableCharacters.Add(Type);
			UE_LOG(LogWTNetwork, Log, TEXT("%d"), Type);
		}
	}
	UE_LOG(LogWTNetwork, Log, TEXT("================RedSelectRandomCharacter================"));
	
	UE_LOG(LogWTNetwork, Log, TEXT("================BlueSelectRandomCharacter================"));
	TArray<ECharacterType> BlueSelectableCharacters{};
	for (uint8 i = 0; i < 7; ++i)
	{
		if (!(WTGameState->BlueButtonState & (1 << i)))
		{
			ECharacterType Type = static_cast<ECharacterType>(1 << i);
			BlueSelectableCharacters.Add(Type);
			UE_LOG(LogWTNetwork, Log, TEXT("%d"), Type);
		}
	}
	UE_LOG(LogWTNetwork, Log, TEXT("================BlueSelectRandomCharacter================"));

	uint8 RedIndex = FMath::RandRange(0, RedSelectableCharacters.Num() - 1);
	uint8 BlueIndex = FMath::RandRange(0, BlueSelectableCharacters.Num() - 1);

	for (APlayerState* PS : WTGameState->PlayerArray)
	{
		AWTPlayerState* WTPS = Cast<AWTPlayerState>(PS);

		if (WTPS->Character == ECharacterType::None)
		{
			if (WTPS->GetTeam())	
			{
				WTPS->Character = BlueSelectableCharacters[BlueIndex];
				BlueSelectableCharacters.RemoveAt(BlueIndex);
				BlueIndex = FMath::RandRange(0, BlueSelectableCharacters.Num() - 1);
			}
			else
			{
				WTPS->Character = RedSelectableCharacters[RedIndex];
				RedSelectableCharacters.RemoveAt(RedIndex);
				RedIndex = FMath::RandRange(0, RedSelectableCharacters.Num() - 1);
			}
		}
		UE_LOG(LogWTNetwork, Log, TEXT("Character - %d"), WTPS->Character);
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
		if (0 == KillerTeam)
		{
			++WTGameState->RedTeamScore;
			
			// 디버깅용
			// WTGameState->RedTeamScore = 30;
			// 디버깅용

			if (DEATHMATCH_GOAL_KILL_COUNT <= WTGameState->RedTeamScore)
			{
				GameOver(WTGameState);
			}
		}
		else
		{
			++WTGameState->BlueTeamScore;
			if (DEATHMATCH_GOAL_KILL_COUNT <= WTGameState->BlueTeamScore)
			{
				GameOver(WTGameState);
			}
		}
	}

	AWTPlayerState* KillerPS = KillerController->GetPlayerState<AWTPlayerState>();
	AWTPlayerState* DeadPS = DeadController->GetPlayerState<AWTPlayerState>();
	if (KillerPS && DeadPS)
	{
		for (AWTPlayerController* WTPC : TActorRange<AWTPlayerController>(GetWorld()))
		{
			WTPC->ClientRPCKillLogUpdate(KillerPS, DeadPS);
		}

		++KillerPS->ResultInfo.KillCount;
		++DeadPS->ResultInfo.DeathCount;
	}
}

void AWTGameMode::StartPlay()
{
	Super::StartPlay();

	for (AWTPlayerStart* PlayerStart : TActorRange<AWTPlayerStart>(GetWorld()))
	{
		if (PlayerStart->Team == false)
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

FTransform AWTGameMode::GetPlayerStartTransform(uint8 Team) const
{	// 맵에 배치된 PlayerStart 의 Transform 을 팀별, 랜덤으로 반환하는 함수	
	if (Team == 0)	// Red Team
	{
		if (RedTeamStartArray.Num() == 0) {
			return FTransform();
		}
		int32 RandIndex = FMath::RandRange(0, RedTeamStartArray.Num() - 1);
		return RedTeamStartArray[RandIndex]->GetActorTransform();
	}
	else 
	{
		if (BlueTeamStartArray.Num() == 0) {
			return FTransform();
		}
		int32 RandIndex = FMath::RandRange(0, BlueTeamStartArray.Num() - 1);
		return BlueTeamStartArray[RandIndex]->GetActorTransform();
	}
}

void AWTGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);

#if WITH_EDITOR
	// 에디터에서는 모든 플레이어가 들어오지 않아도 바로 시작
	
#else
	// 에디터가 아니라면 모든 플레이어들이 들어오면 매치 시작
	if (GetNumPlayers() >= MAX_GAME_PLAYER_NUM)
	{	
		GetWorldTimerManager().SetTimer(SelectTimerHandle, this, &AWTGameMode::SelectTimerUpdate, 1.0f, true);
	}
#endif
}

void AWTGameMode::RestartPlayer(AController* NewPlayer)
{
	if (NewPlayer)
	{
		APawn* OldPawn = NewPlayer->GetPawn();
		// 기존 Pawn이 있다면 제거합니다. 
		if (OldPawn)
		{ 
			OldPawn->Destroy(); 
		}

		// 플레이어 컨트롤러에서 선택된 캐릭터 인덱스와 팀 정보를 읽어옴
		AWTPlayerController* PC = Cast<AWTPlayerController>(NewPlayer);
		int32 DesiredIndex = 1;
		if (PC)
		{
			DesiredIndex = PC->DesiredCharacterIndex;
		}

		// 선택된 캐릭터 인덱스에 해당하는 Pawn 클래스를 선택
		TSubclassOf<APawn> PawnClassToSpawn = AvailableCharacterClasses.IsValidIndex(DesiredIndex - 1) ?
			AvailableCharacterClasses[DesiredIndex - 1] : DefaultPawnClass;

		// 2) SelectedCharacter가 없으면, 기존 DesiredCharacterIndex 기반 분기
		if (!PawnClassToSpawn)
		{
			// 플레이어 컨트롤러에서 인덱스 읽기
			//int32 DesiredIndex = 1;
			if (PC)
			{
				DesiredIndex = PC->DesiredCharacterIndex;
			}

			PawnClassToSpawn = AvailableCharacterClasses.IsValidIndex(DesiredIndex - 1)
				? AvailableCharacterClasses[DesiredIndex - 1]
				: DefaultPawnClass;
		}

		UE_LOG(LogTemp, Warning, TEXT("Restarting player with Pawn class: %s"), *PawnClassToSpawn->GetName());

		IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(NewPlayer->GetPlayerState<APlayerState>());
		uint8 NewTeam = WTPlayerState->GetTeam();
		FTransform SpawnTransform = GetPlayerStartTransform(NewTeam); // 제대로 된 Transform을 받아오는지 확인필요.

		// 오류 방지 로직
		// PawnClassToSpawn이 유효한지 체크
		if (!PawnClassToSpawn)
		{
			UE_LOG(LogTemp, Error, TEXT("[WTGameMode] RestartPlayer: PawnClassToSpawn이 null입니다. DefaultPawnClass=%s"),
				DefaultPawnClass ? *DefaultPawnClass->GetName() : TEXT("None"));
			return; // 바로 리턴하거나, 적절한 예외 처리를 한다
		}

		// 실제로 APawn을 상속했는지 체크
		if (!PawnClassToSpawn->IsChildOf(APawn::StaticClass()))
		{
			UE_LOG(LogTemp, Error, TEXT("[WTGameMode] RestartPlayer: PawnClassToSpawn이 APawn 계열이 아닙니다! 클래스=%s"),
				*PawnClassToSpawn->GetName());
			return; // 혹은 fallback 로직을 넣어서 DefaultPawnClass로 재시도 가능
		}

		// 안전하게 SpawnActor<APawn> 호출
		APawn* NewPawn = GetWorld()->SpawnActor<APawn>(PawnClassToSpawn, SpawnTransform);
		if (!NewPawn)
		{
			UE_LOG(LogTemp, Error, TEXT("[WTGameMode] SpawnActor 실패 (NewPawn=null). 클래스=%s"),
				*PawnClassToSpawn->GetName());
			return;
		}
		NewPlayer->Possess(NewPawn);

		// 새로운 Pawn을 상속받은 이후에 기존 Pawn 제거.
		if (OldPawn)
		{
			OldPawn->Destroy();
		}
	}
}

bool AWTGameMode::TryChangeCharacter(const AController* InController, const ECharacterType& InCharacterType)
{	// PS 와 GS 의 캐릭터 선택 관련 정보 업데이트 시도
	AWTPlayerState* InWTPS = Cast<AWTPlayerState>(InController->GetPlayerState<APlayerState>());
	if (!InWTPS)
	{
		return false;
	}
	
	// Player State 정보 업데이트 (프로퍼티 리플리케이션)
	for (APlayerState* PS : GameState->PlayerArray)
	{ 
		AWTPlayerState* WTPS = Cast<AWTPlayerState>(PS);
		if (!WTPS || WTPS == InWTPS)
		{
			continue;
		}

		bool bSameTeam = (WTPS->GetTeam() == InWTPS->GetTeam());	// 같은 팀 여부 확인
		bool bSameCharacter = (WTPS->Character == InCharacterType);	// 같은 캐릭터 여부 확인. 같은 팀 내 캐릭터 중복 미허용.

		if (bSameTeam && bSameCharacter)
		{	// 같은 팀 / 같은 캐릭터라면 캐릭터 변경 불가함.
			return false;
		}
	}
	

	// Game State 정보 업데이트 (RPC 호출 필요)
	AWTGameState* WTGS = Cast<AWTGameState>(GameState);
	if (!WTGS)
	{
		return false;
	}
	
	// 서버의 ButtonState 업데이트
	if (InWTPS->GetTeam())	// true : Blue
	{	
		WTGS->BlueButtonState &= ~(static_cast<uint8>(InWTPS->Character));
		WTGS->BlueButtonState |= static_cast<uint8>(InCharacterType);
	}
	else
	{	
		WTGS->RedButtonState &= ~(static_cast<uint8>(InWTPS->Character));
		WTGS->RedButtonState |= static_cast<uint8>(InCharacterType);
	}

	// 팀 별로 나눠서 클라이언트에 전송
	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		AWTPlayerController* WTPC = Cast<AWTPlayerController>(PlayerController);
		AWTPlayerState* WTPS = Cast<AWTPlayerState>(PlayerController->GetPlayerState<APlayerState>());
		if (!WTPS)
		{
			continue;
		}

		if (InWTPS->GetTeam() == WTPS->GetTeam() && InWTPS->GetTeam())			// GetTeam() = true : blue
		{// 캐릭터를 변경한 플레이어가 블루팀일 때
			WTPC->ClientRPCButtonState(WTGS->BlueButtonState, InWTPS);
		}
		else if (InWTPS->GetTeam() == WTPS->GetTeam() && !InWTPS->GetTeam())	
		{// 캐릭터를 변경한 플레이어가 레드팀일 때
			WTPC->ClientRPCButtonState(WTGS->RedButtonState, InWTPS);
		}

	}
	InWTPS->Character = InCharacterType;
	return true;
}

void AWTGameMode::SetPlayerSelectedCharacter(AController* NewPlayer)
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
		TSubclassOf<APawn> PawnClassToSpawn = DefaultPawnClass;
		for (uint8 i = 0; i < 7; ++i)
		{
			if (Type & (1 << i))
			{
				// 선택된 캐릭터 인덱스에 해당하는 Pawn 클래스를 선택
				PawnClassToSpawn = AvailableCharacterClasses.IsValidIndex(i) ? AvailableCharacterClasses[i] : DefaultPawnClass;
				break;
			}
		}

		UE_LOG(LogTemp, Warning, TEXT("Restarting player with Pawn class: %s"), *PawnClassToSpawn->GetName());

		IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(NewPlayer->GetPlayerState<APlayerState>());
		uint8 NewTeam = WTPlayerState->GetTeam();
		FTransform SpawnTransform;	// 이쪽에서 제대로된 트랜스폼 받아오지 못함. 수정필요
		if (RedTeamStartArray.IsEmpty() || BlueTeamStartArray.IsEmpty())
		{
			return;
		}
		if (0 == WTPS->GetTeam())	// 초기에 red 팀으로 설정됨
		{
			SpawnTransform = RedTeamStartArray[WTPS->GetPlayerIndex() % 3].Get()->GetTransform();
			// 플레이어가 3명이고, 플레이어 스타트가 3개일 경우를 가정하고 접근중임.
			// 만일 그렇지 않다면 nullptr 접근 오류 날 것! 주의 
		}
		else
		{
			SpawnTransform = BlueTeamStartArray[WTPS->GetPlayerIndex() % 3].Get()->GetTransform();
		}

		// 오류 방지 로직
// PawnClassToSpawn이 유효한지 체크
		if (!PawnClassToSpawn)
		{
			UE_LOG(LogTemp, Error, TEXT("[WTGameMode] RestartPlayer: PawnClassToSpawn이 null입니다. DefaultPawnClass=%s"),
				DefaultPawnClass ? *DefaultPawnClass->GetName() : TEXT("None"));
			return; // 바로 리턴하거나, 적절한 예외 처리를 한다
		}

		// 실제로 APawn을 상속했는지 체크
		if (!PawnClassToSpawn->IsChildOf(APawn::StaticClass()))
		{
			UE_LOG(LogTemp, Error, TEXT("[WTGameMode] RestartPlayer: PawnClassToSpawn이 APawn 계열이 아닙니다! 클래스=%s"),
				*PawnClassToSpawn->GetName());
			return; // 혹은 fallback 로직을 넣어서 DefaultPawnClass로 재시도 가능
		}

		// 안전하게 SpawnActor<APawn> 호출
		APawn* NewPawn = GetWorld()->SpawnActor<APawn>(PawnClassToSpawn, SpawnTransform);
		if (!NewPawn)
		{
			UE_LOG(LogTemp, Error, TEXT("[WTGameMode] SpawnActor 실패 (NewPawn=null). 클래스=%s"),
				*PawnClassToSpawn->GetName());
			return;
		}

		
		NewPlayer->Possess(NewPawn);
	}
}

void AWTGameMode::Logout(AController* Exiting)
{
	Super::Logout(Exiting);

	if (GetNumPlayers() == 0)
	{
		UE_LOG(LogWTNetwork, Warning, TEXT("Server Exit"));
		FGenericPlatformMisc::RequestExit(false);
	}
}
