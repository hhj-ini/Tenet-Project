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

	// 기본 클래스에서 이미 바인딩된 OnHpZero를 제거하고,
	// 파생 클래스의 SetDead()로 다시 바인딩합니다.
	if (Stat)
	{
		Stat->OnHpZero.RemoveAll(this);
		Stat->OnHpZero.AddUObject(this, &AWTCharacterNonPlayer::SetDead);
	}

	SetTeamCollisionPreset();

#if WITH_EDITOR
	if (InvincibilitySphere)
	{
		InvincibilitySphere->SetIsTemporarilyHiddenInEditor(true);
	}
#endif
}