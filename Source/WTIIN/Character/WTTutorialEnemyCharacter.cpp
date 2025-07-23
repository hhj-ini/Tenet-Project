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
	NewStat.AutoGenHp = Stat->GetBaseStat().AutoGenHp + 1000;
	Stat->SetModifierStat(NewStat);

	Super::BeginPlay();
}

void AWTTutorialEnemyCharacter::BeginPlay()
{
    
}

void AWTTutorialEnemyCharacter::SetDead()
{
	Super::SetDead();
	OnTutorialEnemyDied.Broadcast(this);
}

void AWTTutorialEnemyCharacter::OnRespawnTimeExpired()
{
}

void AWTTutorialEnemyCharacter::SetHPMax()
{
	Stat->SetCurrentHp(Stat->GetBaseStat().MaxHp);
    UE_LOG(LogTemp, Warning, TEXT("AWTTutorialEnemyCharacter::SetHPMax - MaxHP: %f | CurrentHp: %f"), Stat->GetBaseStat().MaxHp, Stat->GetCurrentHp());
}