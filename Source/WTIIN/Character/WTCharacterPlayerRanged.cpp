// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterPlayerRanged.h"
#include "EnhancedInputComponent.h"
#include "Interface/WTProjectileInterface.h"

AWTCharacterPlayerRanged::AWTCharacterPlayerRanged()
{
	SelectedCharacter = FName("Descent");
}

void AWTCharacterPlayerRanged::BeginPlay()
{
	Super::BeginPlay();
	
}
