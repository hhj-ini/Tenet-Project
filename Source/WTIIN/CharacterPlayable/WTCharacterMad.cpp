// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayable/WTCharacterMad.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Controller.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/DamageEvents.h"
#include "GameFramework/GameState.h"
#include "ActorSkill/WTSkillArea.h"
#include "ActorSkill/WTRegressionSkillEffect.h"
#include "NiagaraFunctionLibrary.h"
#include "Actor/WTBreakableBlockActor.h"
#include "Physics/WTCollision.h"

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

    // 사운드
    static ConstructorHelpers::FObjectFinder<USoundBase> AttackSoundRef(TEXT("/Game/WTIIN/Sound/Character/Mad/Mad_ATK.Mad_ATK"));
    if (AttackSoundRef.Succeeded())
    {
        AttackSound = AttackSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> SkillSoundRef(TEXT("/Game/WTIIN/Sound/Character/Mad/Mad_Skill.Mad_Skill"));
    if (SkillSoundRef.Succeeded())
    {
        SkillSound = SkillSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagSkillRef(
        TEXT("/Game/WTIIN/Basic_VFX/Niagara/NS_Basic_8.NS_Basic_8")
    );
    if (NiagSkillRef.Succeeded())
    {
        SkillEffect = NiagSkillRef.Object;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to load Dash Skill effect for Tabi"));
    }

    // 캐릭터 스텟 지정
    SelectedCharacter = FName("Mad");

    // 애님 노티파이 설정
    SkillAnimNotifyTime = 0.465f;

    // 스킬 인디케이터 설정
    bUseSkillIndicator = true;
    SkillRangeRadius = 250.f;
    SkillRange = 500.f;

    bUseSkillJoystick = true;

    // 공격 인디케이터 설정
    AttackIndicatorSpec.Shape = EIndicatorShape::Rectangle;
}

void AWTCharacterMad::Attack()
{
    if (!bCanAttack) return;

    Super::Attack();
    SpawnAttackEffect(); // 이펙트 스폰 로직
}

void AWTCharacterMad::AttackHitCheck()
{
    // 공격 시작 시 캐싱
    CachedAttackLocation = GetActorLocation();
    CachedAttackDirection = GetActorForwardVector();
    CachedAttackRotation = GetActorRotation();

    // 디버그 박스 드로우
    FVector Start = CachedAttackLocation + CachedAttackDirection * GetCapsuleComponent()->GetScaledCapsuleRadius();
    FVector BoxCenter = Start + CachedAttackDirection * GetMeleeAttackBoxCenterOffset();
    FQuat BoxRotation = CachedAttackRotation.Quaternion();
    FVector BoxHalfExtent = GetMeleeAttackBoxHalfExtent();

    DrawDebugBox(GetWorld(), BoxCenter, BoxHalfExtent, BoxRotation, FColor::Blue, false, 1.0f, 0, 1.0f);

    // 이펙트 생성
    if (SkillEffect)
    {
        FRotator EffectRot = CachedAttackRotation;
        EffectRot.Pitch = 90.f;

        UNiagaraComponent* NewEffect = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(),
            SkillEffect,
            BoxCenter,
            EffectRot
        );

        if (NewEffect)
        {
            NewEffect->SetVariableVec3(TEXT("CustomVector"), FVector(EffectRot.Pitch, EffectRot.Yaw, EffectRot.Roll));
            AttackEffects.Add(NewEffect);

            // 자동 제거 타이머 등록
            FTimerHandle DestroyHandle;
            GetWorldTimerManager().SetTimer(DestroyHandle, FTimerDelegate::CreateLambda([this, NewEffect]()
                {
                    if (NewEffect && NewEffect->IsValidLowLevel())
                    {
                        NewEffect->Deactivate();
                        NewEffect->DestroyComponent();
                        if (AttackEffects.Contains(NewEffect))
                        {
                            AttackEffects.Remove(NewEffect);
                        }
                    }
                }), 1.2f, false);
        }
    }

    if (IsLocallyControlled())
    {
        // 1초 뒤에 충돌체크할 타이머 설정
        FTimerHandle TimerHandle;
        GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTCharacterMad::PerformDelayedAttackHitCheck, 1.0f, false);
    }
}

void AWTCharacterMad::SpawnAttackEffect()
{
    // EffectRot을 받아와야해서 AttackHitCheck에 구현했습니다.
    AttackHitCheck();
}

void AWTCharacterMad::PerformDelayedAttackHitCheck()
{
    // 캐싱된 위치를 사용하여 실제 충돌 체크(박스 스윕) 수행
    FVector Start = CachedAttackLocation + CachedAttackDirection * GetCapsuleComponent()->GetScaledCapsuleRadius();
    FVector BoxCenter = Start + CachedAttackDirection * GetMeleeAttackBoxCenterOffset();
    FQuat Rotation = CachedAttackRotation.Quaternion();
    FVector BoxHalfExtent = GetMeleeAttackBoxHalfExtent();

    TArray<FHitResult> HitResults;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(MadAttack), false, this);

    bool bHit = GetWorld()->SweepMultiByChannel(
        HitResults,
        BoxCenter,
        BoxCenter,
        Rotation,
        CCHANNEL_WTACTION,
        FCollisionShape::MakeBox(BoxHalfExtent),
        Params
    );

    // 디버그 박스 표시 (적중 시 녹색, 미적중 시 빨간색)
    FColor DebugColor = bHit ? FColor::Green : FColor::Red;
    DrawDebugBox(GetWorld(), BoxCenter, BoxHalfExtent, Rotation, DebugColor, false, 1.0f, 0, 2.0f);
    
    float HitCheckTime = GetWorld()->GetGameState()->GetServerWorldTimeSeconds();

    TSet<AActor*> AlreadyProcessed;
    for (const FHitResult& Hit : HitResults)
    {
        AActor* HitActor = Hit.GetActor();
        if (!HitActor || AlreadyProcessed.Contains(HitActor))
            continue;

        AlreadyProcessed.Add(HitActor);

        AWTCharacterBase* WTHitActor = Cast<AWTCharacterBase>(HitActor);
        AWTCharacterBase* OwnerActor = Cast<AWTCharacterBase>(HitActor ? HitActor->GetOwner() : nullptr);
        IWTInteractableByAttack* Interface = Cast<IWTInteractableByAttack>(Hit.GetActor());

        if (WTHitActor && WTHitActor->GetTeam() != this->GetTeam())
        {
            ServerRPCAttackHit(Hit, HitCheckTime);
        }
        else if (OwnerActor && OwnerActor->GetTeam() != this->GetTeam())
        {
            ServerRPCAttackHit(Hit, HitCheckTime);
        }
        else if (Interface)
        {
            UE_LOG(LogTemp, Warning, TEXT("Actor"));

            // 피격당한 액터가 공격 상호작용 가능한 액터일 때
            if (Interface && Interface->GetInteractableActorType() == AWTBreakableBlockActor::StaticClass())
            {
                ServerRPCAttackHit(Hit, HitCheckTime);
            }
        }
    }
}