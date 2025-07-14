// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTTutorialEnemyCharacter.h"

AWTTutorialEnemyCharacter::AWTTutorialEnemyCharacter()
{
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
