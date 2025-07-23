// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayable/WTCharacterForce.h"
#include "ActorProjectile/WTProjectileForce.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/World.h"
#include "TimerManager.h"

AWTCharacterForce::AWTCharacterForce()
{
    // 스켈레탈 매쉬
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/WTIIN/Model/Force/SM_Force.SM_Force'"));
    if (CharacterMeshRef.Object)
    {
        GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
    }

    // 애니메이션 블루프린트
    static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Game/WTIIN/Animation/Force/ABP_Force.ABP_Force_C"));
    if (AnimInstanceClassRef.Class)
    {
        GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
    }

    // 애님 몽타주
    static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Force/AM_ForceAttack.AM_ForceAttack'"));
    if (AttackMontageRef.Object)
    {
        AttackMontage = AttackMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Force/AM_ForceDead.AM_ForceDead'"));
    if (DeadMontageRef.Object)
    {
        DeadMontage = DeadMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> SkillMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Force/AM_ForceSkill.AM_ForceSkill'"));
    if (SkillMontageRef.Object)
    {
        SkillActionMontage = SkillMontageRef.Object;

        // 새 애니메이션 길이로 SkillTime 업데이트 (애니메이션 재생 시간이 GetPlayLength()로 반환됨)
        SkillTime = SkillActionMontage->GetPlayLength();
    }

    // 사운드
    static ConstructorHelpers::FObjectFinder<USoundBase> AttackSoundRef(TEXT("/Game/WTIIN/Sound/Character/Force/Force_ATK.Force_ATK"));
    if (AttackSoundRef.Succeeded())
    {
        AttackSound = AttackSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> SkillSoundRef(TEXT("/Game/WTIIN/Sound/Character/Force/Force_Skill.Force_Skill"));
    if (SkillSoundRef.Succeeded())
    {
        SkillSound = SkillSoundRef.Object;
    }

    // 캐릭터 스텟 지정
    SelectedCharacter = FName("Force");

    // 스킬 애님 노티파이 설정
    SkillAnimNotifyTime = 0.932f;

    // 투사체 설정
    ProjectileClass = AWTProjectileForce::StaticClass(); // 발사 방식을 직접 선택하도록 

    // 포탈 초기화
    PortalA = nullptr;
    PortalB = nullptr;

    bCanTeleport = true;

    // 스킬 인디케이터 설정
    bUsePortalIndicator = true;
    bUseSkillJoystick = true;

    // 공격 인디케이터 설정
    AttackIndicatorSpec.Shape = EIndicatorShape::Rectangle;
}

void AWTCharacterForce::DeployPortal(FVector SpawnLocation)
{
    UWorld* World = GetWorld();
    if (!World) return;

    FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;

    FRotator LookAtRot = UKismetMathLibrary::FindLookAtRotation(
        GetActorLocation(),  // 캐릭터 월드 위치
        SpawnLocation       // 인디케이터가 정한 위치
    );

    FRotator SpawnRotation(0.0f, LookAtRot.Yaw, 0.0f);

    if (!PortalA)
    {
        PortalA = World->SpawnActor<AWTForcePortal>(AWTForcePortal::StaticClass(), SpawnLocation, SpawnRotation, SpawnParams);
        if (PortalA)
        {
            PortalA->OnDestroyed.AddDynamic(this, &AWTCharacterForce::OnPortalDestroyed);
        }
    }
    else if (!PortalB)
    {
        PortalB = World->SpawnActor<AWTForcePortal>(AWTForcePortal::StaticClass(), SpawnLocation, SpawnRotation, SpawnParams);
        if (PortalB)
        {
            PortalB->OnDestroyed.AddDynamic(this, &AWTCharacterForce::OnPortalDestroyed);
            // 서로 페어링 설정
            PortalA->PairedPortal = PortalB;
            PortalB->PairedPortal = PortalA;
        }
    }
    else
    {
        // 두 포탈이 모두 존재하는 경우 제거 후 재생성
        if (PortalA)
        {
            PortalA->Destroy();
            PortalA = nullptr;
        }
        if (PortalB)
        {
            PortalB->Destroy();
            PortalB = nullptr;
        }
        // 새로 첫 번째 포탈 생성
        PortalA = World->SpawnActor<AWTForcePortal>(AWTForcePortal::StaticClass(), SpawnLocation, SpawnRotation, SpawnParams);
        if (PortalA)
        {
            PortalA->OnDestroyed.AddDynamic(this, &AWTCharacterForce::OnPortalDestroyed);
        }
    }
}

void AWTCharacterForce::OnPortalDestroyed(AActor* DestroyedActor)
{
    // DestroyedActor가 PortalA라면 PortalA 포인터를 nullptr로 설정
    if (DestroyedActor == PortalA)
    {
        PortalA = nullptr;
        // 두 번째 포탈이 아직 설치되지 않았다면, 첫 번째 포탈이 파괴된 시점이므로 에너지 10 회복
        if (!PortalB)
        {
            if (Stat)
            {
                float CurrentEnergy = Stat->GetCurrentEnergy();
                float MaxEnergy = Stat->GetTotalStat().MaxEnergy;
                Stat->SetEnergy(FMath::Clamp(CurrentEnergy + 10.0f, 0.0f, MaxEnergy));
            }
        }
    }
    // DestroyedActor가 PortalB라면 PortalB 포인터를 nullptr로 설정
    else if (DestroyedActor == PortalB)
    {
        PortalB = nullptr;
    }

    // 만약 포탈 중 하나가 파괴되었을 때 (예를 들어, 피해를 4회 입어 파괴된 경우)
    // 남아있는 포탈도 함께 파괴하여 양쪽 포탈이 모두 제거되도록 처리
    if (!PortalA || !PortalB)
    {
        if (PortalA)
        {
            PortalA->Destroy();
            PortalA = nullptr;
        }
        if (PortalB)
        {
            PortalB->Destroy();
            PortalB = nullptr;
        }
    }
}

void AWTCharacterForce::ExecuteSkill()
{
    if (HasAuthority())
    {
        if (IWTPlayerControllerInterface* WTPC = Cast<IWTPlayerControllerInterface>(GetController()))
        {
            FVector CachedLoc = WTPC->GetCachedSkillRemote();
            CachedLoc.Z = 1.0f;
            DeployPortal(CachedLoc);   
        }
    }
}