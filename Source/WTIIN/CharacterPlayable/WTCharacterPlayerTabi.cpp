// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterPlayable/WTCharacterPlayerTabi.h"
#include "Engine/Engine.h"
#include "DrawDebugHelpers.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "ActorSkill/WTSkillArea.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"

AWTCharacterPlayerTabi::AWTCharacterPlayerTabi()
{
	// 스켈레탈 매쉬
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/WTIIN/Model/Tabi/SK_Tabi.SK_Tabi'"));
	if (CharacterMeshRef.Object)
	{
		GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
	}

	// 애니메이션 블루프린트
	static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Game/WTIIN/Animation/Tabi/ABP_Tabi.ABP_Tabi_C"));
	if (AnimInstanceClassRef.Class)
	{
		GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
	}

	// 애님 몽타주
	static ConstructorHelpers::FObjectFinder<UAnimMontage> ComboActionMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Tabi/AM_TabiAttack.AM_TabiAttack'"));
	if (ComboActionMontageRef.Object)
	{
		ComboActionMontage = ComboActionMontageRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Tabi/AM_TabiDead.AM_TabiDead'"));
	if (DeadMontageRef.Object)
	{
		DeadMontage = DeadMontageRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UAnimMontage> SkillMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Tabi/AM_TabiSkill.AM_TabiSkill'"));
	if (SkillMontageRef.Object)
	{
		SkillActionMontage = SkillMontageRef.Object;

		// 새 애니메이션 길이로 SkillTime 업데이트 (애니메이션 재생 시간이 GetPlayLength()로 반환됨)
		SkillTime = SkillActionMontage->GetPlayLength();
	}

	// 캐릭터 스텟 지정
	SelectedCharacter = FName("Tabi");
	bEnableComboAttack = false;

	SkillPlayRate = 2.0f;
	AnimNotifyTime = 1.843f / SkillPlayRate;
}

void AWTCharacterPlayerTabi::BeginPlay()
{
	Super::BeginPlay();
}

void AWTCharacterPlayerTabi::Attack()
{
	Super::Attack();
	// 기본 근접 공격 로직 호출
	//ServerRPCAttack();
}
