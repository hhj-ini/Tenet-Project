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
	Descent = 0,
	Rico = 2,
	Mad = 4,
	Sley = 8,
	Sig = 16,
	Tabi = 32,
	Force = 64,
	None,
	EnemyNotSelected,
	EnemySelected,
	AllyNotSelected
};