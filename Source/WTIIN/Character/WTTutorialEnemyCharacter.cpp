// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTTutorialEnemyCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "UI/WTHpBarWidget.h"
#include "UI/WTEnergyBarWidget.h"

AWTTutorialEnemyCharacter::AWTTutorialEnemyCharacter()
{
	bIsPracticeMode = false;
}

void AWTTutorialEnemyCharacter::SetPracticeMode(bool Mode)
{
	if (Mode)
	{
		GetWorldTimerManager().SetTimer(HandleHPTimerHandle, this, &AWTTutorialEnemyCharacter::SetHPMax, 1.f, true);
	}
	else
	{
		if (HandleHPTimerHandle.IsValid())
		{
			GetWorldTimerManager().ClearTimer(HandleHPTimerHandle);
		}
	}
}

void AWTTutorialEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void AWTTutorialEnemyCharacter::SetDead()
{
	Super::SetDead();
	OnTutorialEnemyDied.Broadcast(this);
	UE_LOG(LogTemp, Warning, TEXT("SetDead - OnTutorialEnemyDied.Broadcast"));
}

void AWTTutorialEnemyCharacter::OnRespawnTimeExpired()
{
}

void AWTTutorialEnemyCharacter::SetHPMax()
{
	Stat->SetCurrentHp(Stat->GetBaseStat().MaxHp);
}
