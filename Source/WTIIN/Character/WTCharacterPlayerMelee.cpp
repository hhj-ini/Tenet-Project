// Fill out your copyright notice in the Description page of Project Settings.


#include "WTCharacterPlayerMelee.h"

AWTCharacterPlayerMelee::AWTCharacterPlayerMelee()
{
}

void AWTCharacterPlayerMelee::BeginPlay()
{
	Super::BeginPlay();
}

void AWTCharacterPlayerMelee::Attack()
{
	// 근접공격 전용 로직을 호출
	ProcessComboCommand();
}

void AWTCharacterPlayerMelee::ExecuteSkill()
{
	AWTCharacterBase::ExecuteSkill();
}
