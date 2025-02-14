// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterStat/WTCharacterStatComponent.h"

// Sets default values for this component's properties
UWTCharacterStatComponent::UWTCharacterStatComponent()
{
	MaxHp = 200.0f;
	CurrentHp = MaxHp;

	MaxMp = 100.0f;
	CurrentMp = MaxMp;
}


// Called when the game starts
void UWTCharacterStatComponent::BeginPlay()
{
	Super::BeginPlay();

	SetHp(MaxHp);	
	SetMp(MaxMp);
}

float UWTCharacterStatComponent::ApplyDamage(float InDamage)
{
	const float PrevHp = CurrentHp;
	const float ActualDamage = FMath::Clamp<float>(InDamage, 0, InDamage);

	SetHp(PrevHp - ActualDamage);
	if (CurrentHp <= KINDA_SMALL_NUMBER)
	{
		OnHpZero.Broadcast();
	}

	return ActualDamage;
}

void UWTCharacterStatComponent::SetHp(float NewHp)
{
	CurrentHp = FMath::Clamp<float>(NewHp, 0.0f, MaxHp);
	
	OnHpChanged.Broadcast(CurrentHp);
}

float UWTCharacterStatComponent::ConsumeMp(float MpCost)
{
	const float PrevMp = CurrentMp;
	const float ActualConMp = FMath::Clamp<float>(MpCost, 0, MpCost);

	SetHp(PrevMp - ActualConMp);
	if (CurrentMp <= KINDA_SMALL_NUMBER)
	{
		OnMpZero.Broadcast();
	}

	return ActualConMp;
}

void UWTCharacterStatComponent::SetMp(float NewMp)
{
	CurrentMp = FMath::Clamp<float>(NewMp, 0.0f, MaxMp);

	OnMpChanged.Broadcast(CurrentMp);
}

