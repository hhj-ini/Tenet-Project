// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterPlayerRanged.h"
#include "EnhancedInputComponent.h"
#include "Interface/WTProjectileInterface.h"

AWTCharacterPlayerRanged::AWTCharacterPlayerRanged()
{
	SelectedCharacter = FName("Descent");
	bEnableComboAttack = false;
}

void AWTCharacterPlayerRanged::BeginPlay()
{
	Super::BeginPlay();
	
}

//void AWTCharacterPlayerRanged::AttackWithDirection(float AttackAngleDegrees)
//{
//	if (bCanAttack)
//	{
//		Super::Attack();
//		// 몽타주 재생 전, 캐릭터 회전을 드래그 방향으로 설정
//		//FRotator NewRotation = GetActorRotation();
//		//NewRotation.Yaw = AttackAngleDegrees;
//		//SetActorRotation(NewRotation);
//
//		// 원거리 공격 수행
//		//ProjectileAttack();
//
//		// (옵션) 몽타주 노티파이나 타이머를 통해 몽타주가 끝난 후,
//		// 다시 이동 입력에 따른 회전 모드로 전환하도록 처리할 수 있습니다.
//	}
//}


