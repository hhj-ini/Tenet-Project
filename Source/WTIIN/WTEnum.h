// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTEnum.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class ECharacterType : uint8
{
	None = 0,
	Descent = 1,
	Rico = 2,
	Mad = 4,
	Sley = 8,
	Sig = 16,
	Tabi = 32,
	Force = 64
};

UENUM(BlueprintType)
enum class ECharSelectType : uint8
{
	EnemyNotSelected,
	EnemySelected,
	AllyNotSelected
};

UENUM(BlueprintType)
enum class EButtonStatus : uint8
{
	None,
	Selected,
	Ready
};

// 튜토리얼 스크립트 관리용
UENUM(BlueprintType)
enum class ETutorialStatus : uint8
{
	None,
	MoveForward,
	AttackBA,
	AttackNPC,
	UseSkill,
	End
};
