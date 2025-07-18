// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTTutorialEnemyCharacter.h"

AWTTutorialEnemyCharacter::AWTTutorialEnemyCharacter()
{
	bIsPracticeMode = false;
}

void AWTTutorialEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (bIsPracticeMode)
	{
		GetWorldTimerManager().SetTimer(HandleHPTimerHandle, this, &AWTTutorialEnemyCharacter::SetHPMax, 1.f, true);
	}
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
