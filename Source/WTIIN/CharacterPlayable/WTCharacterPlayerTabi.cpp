// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterPlayable/WTCharacterPlayerTabi.h"
#include "Engine/Engine.h"
#include "DrawDebugHelpers.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "ActorSkill/WTSkillArea.h"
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
	}

	// 캐릭터 스텟 지정
	SelectedCharacter = FName("Tabi");
}

void AWTCharacterPlayerTabi::BeginPlay()
{
	Super::BeginPlay();
}

void AWTCharacterPlayerTabi::Attack()
{
	// 기본 근접 공격 로직 호출
	ProcessComboCommand();
}

void AWTCharacterPlayerTabi::ExecuteSkill()
{
	if (GetWorld())
	{
		UMaterialInstance* BaseMaterial = LoadObject<UMaterialInstance>(
			nullptr, TEXT("/Game/WTIIN/MaterialLibrary/MI_SkillArea.MI_SkillArea")
		);

		if (!BaseMaterial)
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to load material instance at runtime! Check asset path."));
			return;
		}

		float DesiredRadius = GetSkillAreaRadius();
		float DesiredLifeTime = GetSkillAreaLifeTime();
		FName DesiredEffect = GetSkillAreaEffectType();

		FVector SpawnLocation = GetActorLocation();
		FRotator SpawnRotation = GetActorRotation();
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;

		AWTSkillArea* SkillAreaActor = GetWorld()->SpawnActor<AWTSkillArea>(
			AWTSkillArea::StaticClass(), SpawnLocation, SpawnRotation, SpawnParams
		);

		if (SkillAreaActor)
		{
			SkillAreaActor->InitializeSkillArea(this, BaseMaterial, DesiredRadius, DesiredLifeTime, DesiredEffect);
		}
	}
}
