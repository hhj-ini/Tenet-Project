// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayable/WTCharacterDescent.h"
#include "ActorProjectile/WTProjectileDescent.h"

AWTCharacterDescent::AWTCharacterDescent()
{
	ProjectileClass = AWTProjectileDescent::StaticClass(); // 발사 방식을 직접 선택하도록

	bUseSkillIndicator = true;
}

float AWTCharacterDescent::GetSkillRange() const
{
	return SkillRange;
}

float AWTCharacterDescent::GetSkillSize() const
{
	return SkillSize;
}
