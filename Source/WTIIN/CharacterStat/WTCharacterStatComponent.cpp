// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterStat/WTCharacterStatComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"

// Sets default values for this component's properties
UWTCharacterStatComponent::UWTCharacterStatComponent()
{
	MaxHp = 100.0f;
	CurrentHp = MaxHp;

	MaxEnergy = 100.0f;
	CurrentEnergy = MaxEnergy;
}


// Called when the game starts
void UWTCharacterStatComponent::BeginPlay()
{
	Super::BeginPlay();

	SetHp(MaxHp);	
	SetEnergy(MaxEnergy);

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(EnergyRecoveryTimerHandle, this, &UWTCharacterStatComponent::RegenerateEnergy, 1.0f, true);
	}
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

float UWTCharacterStatComponent::ConsumeEnergy(float EnergyCost)
{
	const float PrevMp = CurrentEnergy;
	const float ActualConsumedEnergy = FMath::Clamp<float>(EnergyCost, 0, EnergyCost);

	SetEnergy(PrevMp - ActualConsumedEnergy);
	/*if (CurrentEnergy <= KINDA_SMALL_NUMBER)
	{
		OnEnergyZero.Broadcast();
	}*/

	return ActualConsumedEnergy;
}

void UWTCharacterStatComponent::SetEnergy(float NewEnergy)
{
	CurrentEnergy = FMath::Clamp<float>(NewEnergy, 0.0f, MaxEnergy);

	OnEnergyChanged.Broadcast(CurrentEnergy);
}

void UWTCharacterStatComponent::RegenerateEnergy()
{
	if (CurrentEnergy < MaxEnergy) {
		SetEnergy(CurrentEnergy + 5.0f);
	}
}

 