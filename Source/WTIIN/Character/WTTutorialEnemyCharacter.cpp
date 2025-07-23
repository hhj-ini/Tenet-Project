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
	FWTCharacterBaseStat NewStat;
	NewStat.MaxHp = Stat->GetBaseStat().MaxHp + 5000;
	NewStat.AutoGenHp = Stat->GetBaseStat().AutoGenHp + 1000;
	Stat->SetModifierStat(NewStat);

	SetupCharacterWidget(OverlayBar->HpBar);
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
