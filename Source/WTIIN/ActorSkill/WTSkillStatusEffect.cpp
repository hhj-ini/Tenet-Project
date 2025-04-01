// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorSkill/WTSkillStatusEffect.h"
#include "WTSkillStatusEffect.h"

void UWTSkillStatusEffect::ApplyEffect_Implementation(AActor* Target)
{
	// 처음 효과가 적용될 때 추가 처리(필요하면)를 구현
}


void UWTSkillStatusEffect::TickEffect_Implementation(AActor* Target, float DeltaTime, AActor* SkillOnwer)
{
	// 매 프레임 효과를 업데이트
}

void UWTSkillStatusEffect::RemoveEffect_Implementation(AActor* Target)
{
	// 효과가 끝날 때 처리할 내용 (예: UI 업데이트 등)
}
