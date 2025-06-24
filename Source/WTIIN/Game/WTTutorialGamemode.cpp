// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTTutorialGamemode.h"
#include "WTTutorialGamemode.h"
#include "Kismet/GameplayStatics.h"
#include "CharacterPlayable/WTCharacterRico.h"
#include "Player/WTPlayerController.h"
#include "UI/WTTutorialScript.h"
#include "Player/WTTutorialController.h"
#include "Engine/TriggerBox.h"
#include "EngineUtils.h"

AWTTutorialGamemode::AWTTutorialGamemode()
{
	DefaultPawnClass = AWTCharacterRico::StaticClass();
	
	// PC 수정 필요
	PlayerControllerClass = AWTTutorialController::StaticClass();
}

void AWTTutorialGamemode::BeginPlay()
{
	Super::BeginPlay();

	CurrentStatus = ETutorialStatus::MoveForward;

	if (ATriggerBox* Trigger = *TActorIterator<ATriggerBox>(GetWorld()))
	{
		Trigger->OnActorBeginOverlap.AddDynamic(this, &AWTTutorialGamemode::OnTriggerBeginOverlap);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Trigger Null"));
	}

}

void AWTTutorialGamemode::SetPC(AWTTutorialController* InPC)
{
	PC = InPC;
	UE_LOG(LogTemp, Warning, TEXT("GM Received PC UniqueID: %u | Pointer: %p"), InPC->GetUniqueID(), InPC);

}


void AWTTutorialGamemode::OnTriggerBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	if (CurrentStatus == ETutorialStatus::MoveForward)
	{
		ChangeStatus(ETutorialStatus::AttackBA);
		UE_LOG(LogTemp, Warning, TEXT("CurrentStatus: AttackBA"));
	}
}

void AWTTutorialGamemode::ChangeStatus(ETutorialStatus Status)
{
	if (PC)
	{
		CurrentStatus = Status;
		PC->ScriptWidget->AddScript(Status);

	}
}
