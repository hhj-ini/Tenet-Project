// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayable/WTCharacterDescent.h"

// 스킬 디버그를 위함
#include "ActorProjectile/WTProjectileDescent.h"
#include "ActorProjectile/WTProjectileLinear.h"
#include "ActorProjectile/WTProjectileSig.h"

#include "ActorSkill/WTSkillArea.h"
#include "ActorSkill/WTProjectileSpeedSkillEffect.h"

#include "Kismet/GameplayStatics.h"

AWTCharacterDescent::AWTCharacterDescent()
{
    // 스켈레탈 매쉬
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/WTIIN/Model/Descent/SM_Descent.SM_Descent'"));
    if (CharacterMeshRef.Object)
    {
        GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
    }

    // 애니메이션 블루프린트
    static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Game/WTIIN/Animation/Descent/ABP_Descent.ABP_Descent_C"));
    if (AnimInstanceClassRef.Class)
    {
        GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
    }

    // 애님 몽타주
    static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Descent/AM_DescentAttack.AM_DescentAttack'"));
    if (AttackMontageRef.Object)
    {
        AttackMontage = AttackMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Descent/AM_DescentDead.AM_DescentDead'"));
    if (DeadMontageRef.Object)
    {
        DeadMontage = DeadMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> SkillMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Descent/AM_DescentSkill.AM_DescentSkill'"));
    if (SkillMontageRef.Object)
    {
        SkillActionMontage = SkillMontageRef.Object;

        // 새 애니메이션 길이로 SkillTime 업데이트 (애니메이션 재생 시간이 GetPlayLength()로 반환됨)
        SkillTime = SkillActionMontage->GetPlayLength();
    }

    // 사운드
    static ConstructorHelpers::FObjectFinder<USoundBase> AttackSoundRef(TEXT("/Game/WTIIN/Sound/Character/Descent/Descent_ATK.Descent_ATK"));
    if (AttackSoundRef.Succeeded())
    {
        AttackSound = AttackSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> SkillSoundRef(TEXT("/Game/WTIIN/Sound/Character/Descent/Descent_Skill.Descent_Skill"));
    if (SkillSoundRef.Succeeded())
    {
        SkillSound = SkillSoundRef.Object;
    }

    // 캐릭터 스텟 지정
	SelectedCharacter = FName("Descent");

    // 스킬 애님 노티파이 설정
    SkillAnimNotifyTime = 0.932f;

    // 투사체 설정
    ProjectileClass = AWTProjectileDescent::StaticClass(); // 발사 방식을 직접 선택하도록 

    // 스킬 인디케이터 설정
    bUseSkillIndicator = true;
    SkillRangeRadius = 350.f;
    SkillRange = 500.f;

    bUseSkillJoystick = true;

    // 공격 인디케이터 설정
    AttackIndicatorSpec.Shape = EIndicatorShape::Rectangle;
}
