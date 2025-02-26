// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterPlayable/WTCharacterPlayerTabi.h"
#include "Engine/Engine.h"
#include "DrawDebugHelpers.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Components/CapsuleComponent.h"

AWTCharacterPlayerTabi::AWTCharacterPlayerTabi()
{
	SelectedCharacter = FName("Tabi");
}

void AWTCharacterPlayerTabi::BeginPlay()
{
	Super::BeginPlay();
}

void AWTCharacterPlayerTabi::Attack()
{
	// 기본 근접 공격 로직 호출
	ProcessComboCommand();
}