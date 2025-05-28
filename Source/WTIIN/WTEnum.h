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
	EnemyNotSelected,
	EnemySelected,
	AllyNotSelected,
	Descent,
	Rico,
	Mad,
	Sley,
	Sig,
	Tabi,
	Force,
	None
};