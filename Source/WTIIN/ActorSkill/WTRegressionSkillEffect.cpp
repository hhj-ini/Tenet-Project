// Fill out your copyright notice in the Description page of Project Settings.


#include "WTRegressionSkillEffect.h"
#include "GameFramework/Character.h"

void UWTRegressionSkillEffect::ApplyEffect_Implementation(AActor* Target)
{
	if (ACharacter* Character = Cast<ACharacter>(Target))
	{
		
	}

}

void UWTRegressionSkillEffect::RemoveEffect_Implementation(AActor* Target)
{
	if (ACharacter* Character = Cast<ACharacter>(Target))
	{

	}
}
