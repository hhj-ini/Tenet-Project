// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTEnum.generated.h"

/**
 * 
 */
UENUM()
enum class ECharacterControlType : uint8
{
	Shoulder,
	Top
};

UENUM(BlueprintType)
enum class ECharacterType : uint8
{
	None = 0,		// 0000'0000 = NONE
	Descent = 1,	// 0000'0001 = Descent
	Rico = 2,		// 0000'0010 = Rico
	Mad = 4,		// 0000'0100 = Mad
	Sley = 8,		// 0000'1000 = Sley
	Sig = 16,		// 0001'0000 = Sig
	Tabi = 32,		// 0010'0000 = Tabi
	Force = 64		// 0100'0000 Force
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

UENUM(BlueprintType)
enum class EIndicatorShape : uint8 {
	Rectangle UMETA(DisplayName = "Rectangle"),
	Sector    UMETA(DisplayName = "Sector")
};

// 튜토리얼 스크립트 관리용
UENUM(BlueprintType)
enum class ETutorialStatus : uint8
{
	None,
	InputName,
	MoveForward,
	AttackBA,
	AttackNPC,
	UseSkill,
	End
};

