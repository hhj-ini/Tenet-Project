// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterPlayable/WTCharacterTabi.h"
#include "Engine/Engine.h"
#include "DrawDebugHelpers.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "ActorSkill/WTSkillArea.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "Components/CapsuleComponent.h"

AWTCharacterTabi::AWTCharacterTabi()
{
	// 스켈레탈 매쉬
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/WTIIN/Model/Tabi/SM_Tabi.SM_Tabi'"));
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
	static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Tabi/AM_TabiAttack.AM_TabiAttack'"));
	if (AttackMontageRef.Object)
	{
		AttackMontage = AttackMontageRef.Object;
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

	// Niagara 시스템 로드
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagRef(
		TEXT("/Game/WTIIN/StylizedToonSlash01/Particles/Niagara/NS_ky_slash.NS_ky_slash")
	);
	if (NiagRef.Succeeded())
	{
		MeleeAttackEffect = NiagRef.Object;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to load Niagara attack effect for Tabi"));
	}

	// 사운드
	static ConstructorHelpers::FObjectFinder<USoundBase> AttackSoundRef(TEXT("/Game/WTIIN/Sound/Character/Tabi/Tabi_ATK.Tabi_ATK"));
	if (AttackSoundRef.Succeeded())
	{
		AttackSound = AttackSoundRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<USoundBase> SkillSoundRef(TEXT("/Game/WTIIN/Sound/Character/Tabi/Tabi_Skill.Tabi_Skill"));
	if (SkillSoundRef.Succeeded())
	{
		SkillSound = SkillSoundRef.Object;
	}

	// 캐릭터 스텟 지정
	SelectedCharacter = FName("Tabi");
	 
	SkillPlayRate = 1.0f;
	SkillAnimNotifyTime = 0.557f / SkillPlayRate;

	// 공격 인디케이터 설정
	AttackIndicatorSpec.Shape = EIndicatorShape::Rectangle;
	AttackIndicatorSpec.Width = 300.f;
}

void AWTCharacterTabi::BeginPlay()
{
	Super::BeginPlay();
}

void AWTCharacterTabi::Attack()
{
	if (!bCanAttack) return;

	Super::Attack();

	// 타이머로 딜레이 주기
	if (EffectDelay > 0.f)
	{
		GetWorld()->GetTimerManager().SetTimer(
			AttackEffectTimerHandle,
			this,
			&AWTCharacterTabi::SpawnAttackEffect,
			EffectDelay,
			false
		);
	}
	else
	{
		SpawnAttackEffect();
	}
}

void AWTCharacterTabi::AttackWithDirection(float AttackAngleDegrees)
{
	Super::AttackWithDirection(AttackAngleDegrees);

	// 타이머로 딜레이 주기
	if (EffectDelay > 0.f)
	{
		PlayAttackEffect();
	}
	else
	{
		SpawnAttackEffect();
	}
}

void AWTCharacterTabi::SpawnAttackEffect()
{
	if (!MeleeAttackEffect) return;
	
	FVector SpawnLocation = GetActorLocation() + GetActorForwardVector() * 100.f;
	FRotator SpawnRotation = GetActorRotation();
	SpawnRotation.Roll += -90.f;
	
	// Niagara 시스템 스폰
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(
		GetWorld(),
		MeleeAttackEffect,
		SpawnLocation,
		SpawnRotation
	);
}

void AWTCharacterTabi::PlayAttackEffect()
{
	GetWorld()->GetTimerManager().SetTimer(
		AttackEffectTimerHandle,
		this,
		&AWTCharacterTabi::SpawnAttackEffect,
		EffectDelay,
		false
	);
}
