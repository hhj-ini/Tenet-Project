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
	bIsPracticeMode = Mode;

	FWTCharacterBaseStat NewStat;
	NewStat.MaxHp = Stat->GetBaseStat().MaxHp + 5000;
	NewStat.AutoGenHp = Stat->GetBaseStat().AutoGenHp + 2000;
	Stat->SetModifierStat(NewStat);
	Stat->SetHp(NewStat.MaxHp);
	Super::BeginPlay();
}

void AWTTutorialEnemyCharacter::SetTutorialMode()
{
	Super::BeginPlay();
}

void AWTTutorialEnemyCharacter::BeginPlay()
{
	// BeginPlay 아무것도 하지 않도록 설정.
}

void AWTTutorialEnemyCharacter::SetDead()
{
	Super::SetDead();
	OnTutorialEnemyDied.Broadcast(this);
}

void AWTTutorialEnemyCharacter::OnRespawnTimeExpired()
{
}