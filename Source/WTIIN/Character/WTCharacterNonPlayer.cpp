// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterNonPlayer.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Actor/WTPlayerGrave.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UI/WTWidgetComponent.h"
#include "UI/WTHpBarWidget.h"
#include "UI/WTEnergyBarWidget.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

AWTCharacterNonPlayer::AWTCharacterNonPlayer()
{
	// 현재 디버그용 캐릭터 선택
	SelectedCharacter = FName("Tabi");
}

void AWTCharacterNonPlayer::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	SetTeamCollisionPreset();

#if WITH_EDITOR
	if (InvincibilitySphere)
	{
		InvincibilitySphere->SetIsTemporarilyHiddenInEditor(true);
	}
#endif
}