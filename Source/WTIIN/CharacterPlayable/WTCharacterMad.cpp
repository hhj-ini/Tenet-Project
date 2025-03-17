// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayable/WTCharacterMad.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Controller.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/DamageEvents.h"

AWTCharacterMad::AWTCharacterMad()
{
    // 스켈레탈 매쉬
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/WTIIN/Model/Mad/SM_Mad.SM_Mad'"));
    if (CharacterMeshRef.Object)
    {
        GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
    }

    // 애니메이션 블루프린트
    static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Game/WTIIN/Animation/Mad/ABP_Mad.ABP_Mad_C"));
    if (AnimInstanceClassRef.Class)
    {
        GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
    }

    // 애님 몽타주
    static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Mad/AM_MadAttack.AM_MadAttack'"));
    if (AttackMontageRef.Object)
    {
        AttackMontage = AttackMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Mad/AM_MadDead.AM_MadDead'"));
    if (DeadMontageRef.Object)
    {
        DeadMontage = DeadMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> SkillMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Mad/AM_MadSkill.AM_MadSkill'"));
    if (SkillMontageRef.Object)
    {
        SkillActionMontage = SkillMontageRef.Object;

        // 새 애니메이션 길이로 SkillTime 업데이트 (애니메이션 재생 시간이 GetPlayLength()로 반환됨)
        SkillTime = SkillActionMontage->GetPlayLength();
    }

    // 캐릭터 스텟 지정
    SelectedCharacter = FName("Mad");

    // 애님 노티파이 설정
    SkillAnimNotifyTime = 0.465f;
}

void AWTCharacterMad::AttackHitCheck()
{
    // 공격 시작 시점의 전방 벡터와 회전을 캐싱합니다.
    CachedAttackDirection = GetActorForwardVector();
    CachedAttackRotation = GetActorRotation();  // 공격 시점의 회전도 함께 저장

    // 공격 몽타주 일시 정지
    if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
    {
        if (AttackMontage && AnimInstance->Montage_IsPlaying(AttackMontage))
        {
            AnimInstance->Montage_Pause(AttackMontage);
        }
    }

    // Capsule 반경을 고려하여 시작 위치 계산
    FVector Start = GetActorLocation() + CachedAttackDirection * GetCapsuleComponent()->GetScaledCapsuleRadius();
    // 박스 중심은 시작 위치에서 추가 전방 오프셋(GetMeleeAttackBoxCenterOffset())만큼 이동
    FVector BoxCenter = Start + CachedAttackDirection * GetMeleeAttackBoxCenterOffset();
    // 박스 회전은 캐싱된 공격 회전을 사용합니다.
    FQuat BoxRotation = CachedAttackRotation.Quaternion();
    FVector BoxHalfExtent = GetMeleeAttackBoxHalfExtent();

    // 파란색 박스로 표시 (1초 동안)
    DrawDebugBox(GetWorld(), BoxCenter, BoxHalfExtent, BoxRotation, FColor::Blue, false, 1.0f, 0, 1.0f);

    // 1초 후에 실제 충돌체크 및 몽타주 재개
    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTCharacterMad::PerformDelayedAttackHitCheck, 1.0f, false);
}

void AWTCharacterMad::PerformDelayedAttackHitCheck()
{
    // 공격 몽타주 재개
    if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
    {
        if (AttackMontage)
        {
            AnimInstance->Montage_Resume(AttackMontage);
        }
    }

    // 실제 충돌체크 수행 (박스 스윕)
    FVector Start = GetActorLocation() + CachedAttackDirection * GetCapsuleComponent()->GetScaledCapsuleRadius();
    FVector BoxCenter = Start + CachedAttackDirection * GetMeleeAttackBoxCenterOffset();
    // 여기서 GetActorRotation() 대신 캐싱된 회전을 사용합니다.
    FQuat Rotation = CachedAttackRotation.Quaternion();
    FVector BoxHalfExtent = GetMeleeAttackBoxHalfExtent();

    FHitResult HitResult;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(MadAttack), false, this);

    bool bHit = GetWorld()->SweepSingleByChannel(
        HitResult,
        BoxCenter,
        BoxCenter,  // 시작과 끝이 같으므로 고정된 박스 영역 검사
        Rotation,
        ECC_Pawn,   // Pawn 충돌 채널 (필요 시 수정)
        FCollisionShape::MakeBox(BoxHalfExtent),
        Params
    );

    // 디버그 박스로 적중 여부 시각화: 적중 시 녹색, 미적중 시 빨간색 (1초간 표시)
    FColor DebugColor = bHit ? FColor::Green : FColor::Red;
    DrawDebugBox(GetWorld(), BoxCenter, BoxHalfExtent, Rotation, DebugColor, false, 1.0f, 0, 2.0f);

    if (bHit)
    {
        float AttackDamage = Stat->GetTotalStat().AttackDamage;
        FDamageEvent DamageEvent;
        if (AActor* HitActor = HitResult.GetActor())
        {
            // 실제 데미지 적용
            HitActor->TakeDamage(AttackDamage, DamageEvent, GetController(), this);
        }
    }
}