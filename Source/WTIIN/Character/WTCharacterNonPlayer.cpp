// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterNonPlayer.h"

AWTCharacterNonPlayer::AWTCharacterNonPlayer()
{
	// 현재 디버그용 캐릭터 선택
	SelectedCharacter = FName("Tabi");
}

void AWTCharacterNonPlayer::SetDead()
{
	Super::SetDead();

	TWeakObjectPtr<AWTCharacterNonPlayer> WeakThis(this);

	FTimerHandle DeadTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(DeadTimerHandle, FTimerDelegate::CreateLambda(
		[WeakThis]()
		{
			if (WeakThis.IsValid()) { WeakThis->Destroy(); }
		}
	), DeadEventDelayTime, false);
}
