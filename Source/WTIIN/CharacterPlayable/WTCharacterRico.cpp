// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayable/WTCharacterRico.h"
#include "ActorProjectile/WTProjectileRico.h"

AWTCharacterRico::AWTCharacterRico()
{
    // 스켈레탈 매쉬
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/WTIIN/Model/Rico/SM_Rico.SM_Rico'"));
    if (CharacterMeshRef.Object)
    {
        GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
    }

    // 애니메이션 블루프린트
    static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Game/WTIIN/Animation/Rico/ABP_Rico.ABP_Rico_C"));
    if (AnimInstanceClassRef.Class)
    {
        GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
    }

    // 애님 몽타주
    static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Rico/AM_RicoAttack.AM_RicoAttack'"));
    if (AttackMontageRef.Object)
    {
        AttackMontage = AttackMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Rico/AM_RicoDead.AM_RicoDead'"));
    if (DeadMontageRef.Object)
    {
        DeadMontage = DeadMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> SkillMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Rico/AM_RicoSkill.AM_RicoSkill'"));
    if (SkillMontageRef.Object)
    {
        SkillActionMontage = SkillMontageRef.Object;

        // 새 애니메이션 길이로 SkillTime 업데이트 (애니메이션 재생 시간이 GetPlayLength()로 반환됨)
        SkillTime = SkillActionMontage->GetPlayLength();
    }

    // 캐릭터 스텟 지정
    SelectedCharacter = FName("Rico");

    // 스킬 애님 노티파이 설정
    SkillAnimNotifyTime = 0.932f;

    // 투사체 설정
    ProjectileClass = AWTProjectileRico::StaticClass(); // 발사 방식을 직접 선택하도록 
}

void AWTCharacterRico::ExecuteSkill()
{
    //ServerRPCSpawnProjectile(this);
}
