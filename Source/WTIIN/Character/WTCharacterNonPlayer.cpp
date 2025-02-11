// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterNonPlayer.h"

AWTCharacterNonPlayer::AWTCharacterNonPlayer()
{
}

void AWTCharacterNonPlayer::SetDead()
{
	Super::SetDead();

	FTimerHandle DeadTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(DeadTimerHandle, FTimerDelegate::CreateLambda(
		[&]()
		{
			Destroy();
		}
	), DeadEventDelayTime, false);
}
