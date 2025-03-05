// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterPlayerRanged.h"
#include "EnhancedInputComponent.h"
#include "Interface/WTProjectileInterface.h"

AWTCharacterPlayerRanged::AWTCharacterPlayerRanged()
{
}

void AWTCharacterPlayerRanged::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWTCharacterPlayerRanged::Attack()
{
	// 근접공격 전용 로직을 호출
	UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("Ranged Attack"));
	LinearProjectileAttack();

}
