// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTTutorialGamemode.h"
#include "Kismet/GameplayStatics.h"
#include "CharacterPlayable/WTCharacterRico.h"
#include "Actor/WTBreakableBlockActor.h"
#include "Player/WTPlayerController.h"
#include "UI/WTTutorialScript.h"
#include "Player/WTTutorialController.h"
#include "Character/WTTutorialEnemyCharacter.h"
#include "Game/WTPlayerState.h"
#include "Engine/TriggerBox.h"
#include "TimerManager.h"  // SetTimer 쓰려면 필요
#include "EngineUtils.h"
#include "UI/WTInput.h"
#include "UI/WTPracticeMode.h"
#include "Actor/WTBALocationIndicator.h"
#include "Actor/WTBGMManager.h"

AWTTutorialGamemode::AWTTutorialGamemode()
{
	DefaultPawnClass = AWTCharacterRico::StaticClass();
	
	PlayerControllerClass = AWTTutorialController::StaticClass();

	PlayerStateClass = AWTPlayerState::StaticClass();

	static ConstructorHelpers::FClassFinder<AWTTutorialEnemyCharacter> EnemyCharacterRef(TEXT("/Script/WTIIN.WTTutorialEnemyCharacter"));
	if (EnemyCharacterRef.Succeeded())
	{
		EnemyCharacterClass = EnemyCharacterRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTPracticeMode> PracticeModeWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_PracticeMode.WBP_PracticeMode_C"));
	if (PracticeModeWidgetClassRef.Succeeded())
	{
		PracticeModeWidgetClass = PracticeModeWidgetClassRef.Class;
	}
	
	// 이미 튜토리얼을 플레이했는지 플래그 설정
	if (UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
	{
		bIsAlreadyPlayed = true;
	}
}

void AWTTutorialGamemode::BeginPlay()
{
	Super::BeginPlay();

	// 튜토리얼 상태 변경
	if (bIsAlreadyPlayed)
	{
		CurrentStatus = ETutorialStatus::MoveForward;
		AddButtonWidgetToViewport();
	}
	else
	{
		CurrentStatus = ETutorialStatus::InputName;
	}

	// BGMManger 스폰
	AWTBGMManager* BGMManager = GetWorld()->SpawnActor<AWTBGMManager>(AWTBGMManager::StaticClass(), FTransform::Identity);
	if (BGMManager)
	{
		UE_LOG(LogTemp, Warning, TEXT("BGMManager Spawned"));
	}

	// TriggerBox 이벤트 바인딩
	if (ATriggerBox* Trigger = *TActorIterator<ATriggerBox>(GetWorld()))
	{
		Trigger->OnActorBeginOverlap.AddDynamic(this, &AWTTutorialGamemode::OnTriggerBeginOverlap);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Trigger Null"));
	}

	// BA 이벤트 바인딩 및 BA Indicator Spawn
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWTBreakableBlockActor::StaticClass(), FoundActors);

	for (AActor* Actor : FoundActors)
	{
		AWTBreakableBlockActor* BA = Cast<AWTBreakableBlockActor>(Actor);
		if (BA)
		{
			BreakableActors.Add(BA);
			BA->OnTargetActorDestroyed.AddDynamic(this, &AWTTutorialGamemode::OnTutorialBADestroyed);
			BA->OnTargetActorRestored.AddDynamic(this, &AWTTutorialGamemode::OnTutorialBARestored);

			FTimerHandle DelayHandle;

			TWeakObjectPtr<AWTBreakableBlockActor> WeakBA = BA;
			TWeakObjectPtr<AActor> WeakThis(this);

			GetWorld()->GetTimerManager().SetTimer(DelayHandle, [WeakBA, WeakThis]()
				{
					if (!WeakThis.IsValid())
						return;

					if (AWTBreakableBlockActor* StrongBA = WeakBA.Get())
					{
						if (StrongBA->GetGeometryCollectionComponent())
						{
							if (StrongBA->Indicator)
							{
								if (AWTBALocationIndicator* Indicator = Cast<AWTBALocationIndicator>(StrongBA->Indicator->GetChildActor()))
								{
									Indicator->ChangeMaterialForTutorial();
									Indicator->SetActorHiddenInGame(true);
								}
							}
						}
					}
				}, 0.05f, false);
		}
	}

	// Tutorial Enemy Character 이벤트 바인딩
	SpawnTutorialEnemyCharacter();

	TArray<AActor*> FoundCharacters;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWTTutorialEnemyCharacter::StaticClass(), FoundCharacters);
	for (AActor* Actor : FoundCharacters)
	{
		AWTTutorialEnemyCharacter* FoundEnemy = Cast<AWTTutorialEnemyCharacter>(Actor);
		if (FoundEnemy)
		{
			TutorialEnemyCharacter = FoundEnemy;
			TutorialEnemyCharacter->OnTutorialEnemyDied.AddDynamic(this, &AWTTutorialGamemode::OnTutorialEnemyCharacterDied);
		}
	}
}

void AWTTutorialGamemode::OnTriggerBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	if (CurrentStatus == ETutorialStatus::MoveForward)
	{
		ChangeStatus(ETutorialStatus::AttackBA);
		UE_LOG(LogTemp, Warning, TEXT("CurrentStatus: AttackBA"));
	}
}

void AWTTutorialGamemode::OnTutorialBADestroyed(AActor* DestroyedActor)
{
	UE_LOG(LogTemp, Warning, TEXT("AWTTutorialGamemode::OnTutorialBADestroyed Called"));
	if (CurrentStatus == ETutorialStatus::AttackBA)
	{
		ChangeStatus(ETutorialStatus::AttackNPC);
		UE_LOG(LogTemp, Warning, TEXT("Current Status - AttackNPC"));
	}
}

void AWTTutorialGamemode::OnTutorialEnemyCharacterDied(AWTTutorialEnemyCharacter* InDeadCharacter)
{
	if (CurrentStatus == ETutorialStatus::AttackNPC)
	{
		ChangeStatus(ETutorialStatus::UseSkill);
		SetBAIndicatorVisible(true);
		UE_LOG(LogTemp, Warning, TEXT("Current Status - UseSkill"));
	}
}

void AWTTutorialGamemode::OnTutorialBARestored(AActor* RestoredActor)
{
	if (CurrentStatus == ETutorialStatus::UseSkill)
	{
		ChangeStatus(ETutorialStatus::End);
		UE_LOG(LogTemp, Warning, TEXT("Current Status - End"));
	}
}

void AWTTutorialGamemode::RegisterInputWidget(UWTInput* InputWidget)
{
	if (InputWidget)
	{
		InputWidget->OnInputWidgetRemoved.AddDynamic(this, &AWTTutorialGamemode::HandleInputWidgetClosed);
	}
}

void AWTTutorialGamemode::HandleInputWidgetClosed()
{
	if (CurrentStatus == ETutorialStatus::InputName)
	{
		GetPC()->ChangeStatus(ETutorialStatus::MoveForward);
		AddButtonWidgetToViewport();
	}
}

void AWTTutorialGamemode::SpawnTutorialEnemyCharacter()
{
	FVector SpawnLocation = FVector(-300.f, 0.f, 132.f);
	FRotator SpawnRotation = FRotator(0.f, 0.f, 0.f);

	if (!EnemyCharacterClass) return;

	UWorld* World = GetWorld();
	if (!World) return;

	AWTTutorialEnemyCharacter* SpawnedEnemy = World->SpawnActor<AWTTutorialEnemyCharacter>(EnemyCharacterClass, SpawnLocation, SpawnRotation);
	
	if (SpawnedEnemy)
	{
		UE_LOG(LogTemp, Warning, TEXT("Tutorial Enemy Spawned"));
		SpawnedEnemy->SetTutorialMode();

		APlayerState* NewPlayerState = World->SpawnActor<AWTPlayerState>(AWTPlayerState::StaticClass());
		if (NewPlayerState)
		{
			SpawnedEnemy->SetPlayerState(NewPlayerState);
			AWTPlayerState* WTPS = Cast<AWTPlayerState>(SpawnedEnemy->GetPlayerState<AWTPlayerState>());
			if (WTPS)
			{
				WTPS->SetTeam(1);
				UE_LOG(LogTemp, Log, TEXT("Tutorial Enemy SetTeam"));
			}
		}
	}
}

void AWTTutorialGamemode::AddButtonWidgetToViewport()
{
	if (PracticeModeWidgetClass)
	{
		PracticeModeWidget = CreateWidget<UWTPracticeMode>(GetWorld(), PracticeModeWidgetClass);
		if (PracticeModeWidget)
		{
			PracticeModeWidget->SetSelectCharacterButtonVisiblity(false);
			PracticeModeWidget->AddToViewport();
		}
	}
}

void AWTTutorialGamemode::OpenMainMenu()
{
	// 1) 이미 타이머가 돌고 있다면 취소
	GetWorldTimerManager().ClearTimer(MainMenuTimerHandle);

	// 2) 약한 참조 캡처
	TWeakObjectPtr<AWTTutorialGamemode> WeakThis(this);

	// 3) 5초 뒤에 실제 레벨 전환
	GetWorldTimerManager().SetTimer(
		MainMenuTimerHandle,
		FTimerDelegate::CreateLambda([WeakThis]()
			{
				if (!WeakThis.IsValid()) return;
				// 안전하게 레벨 전환
				UGameplayStatics::OpenLevel(WeakThis.Get(), FName(TEXT("MainMenuLevel")), true);
			}),
		5.0f,
		false
	);
}

void AWTTutorialGamemode::ChangeStatus(ETutorialStatus Status)
{
	CurrentStatus = Status;

	GetPC()->ChangeStatus(Status);
}

AWTTutorialController* AWTTutorialGamemode::GetPC()
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PlayerController)
	{
		AWTTutorialController* PC = Cast<AWTTutorialController>(PlayerController);
		if (PC)
		{
			return PC;
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Invalid WTPC"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid PC"));
	}

	return nullptr;
}

AWTBALocationIndicator* AWTTutorialGamemode::SpawnBAIndicator(FVector Location)
{
	AWTBALocationIndicator* Indicator = GetWorld()->SpawnActor<AWTBALocationIndicator>();

	FVector IndicatorLocation = FVector(Location.X, Location.Y, Location.Z + 5.f);

	Indicator->SetActorLocation(IndicatorLocation);
	return Indicator;
}

void AWTTutorialGamemode::SetBAIndicatorVisible(bool Mode)
{
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWTBreakableBlockActor::StaticClass(), FoundActors);

	for (AActor* Actor : FoundActors)
	{
		AWTBreakableBlockActor* BA = Cast<AWTBreakableBlockActor>(Actor);
		if (BA)
		{
			AWTBALocationIndicator* Indicator = Cast<AWTBALocationIndicator>(BA->Indicator->GetChildActor());
			if (Indicator)
			{
				Indicator->SetActorHiddenInGame(!Mode);
			}
		}
	}
}
