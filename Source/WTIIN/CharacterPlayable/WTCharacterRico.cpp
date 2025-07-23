// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayable/WTCharacterRico.h"
#include "ActorProjectile/WTProjectileRico.h"
#include "ActorProjectile/WTRicoSkillProjectile.h"
#include "Player/WTPlayerController.h"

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

    // 사운드
    static ConstructorHelpers::FObjectFinder<USoundBase> AttackSoundRef(TEXT("/Game/WTIIN/Sound/Character/Rico/Rico_ATK.Rico_ATK"));
    if (AttackSoundRef.Succeeded())
    {
        AttackSound = AttackSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> SkillSoundRef(TEXT("/Game/WTIIN/Sound/Character/Rico/Rico_Skill.Rico_Skill"));
    if (SkillSoundRef.Succeeded())
    {
        SkillSound = SkillSoundRef.Object;
    }

    // 캐릭터 스텟 지정
    SelectedCharacter = FName("Rico");

    // 스킬 애님 노티파이 설정
    SkillAnimNotifyTime = 0.932f;

    // 투사체 설정
    ProjectileClass = AWTProjectileRico::StaticClass(); // 발사 방식을 직접 선택하도록 

    bUseSkillJoystick = true;
    bUseSkillIndicator = false;
    bUseSkillAttackIndicator = true;

    // AttackIndicator 설정
    AttackIndicatorSpec.Shape = EIndicatorShape::Rectangle;
    AttackIndicatorSpec.Width = 100.f;
    AttackIndicatorSpec.Depth = 100.f;

    SkillIndicatorSpec.Shape = EIndicatorShape::Rectangle;
    SkillIndicatorSpec.Width = 100.f;
    SkillIndicatorSpec.Depth = 1000.f;
}

void AWTCharacterRico::ExecuteSkill()
{
    // 서버에서만 발사체를 스폰하도록
    if (!HasAuthority())
    {
        return;
    }

    if (UWorld* World = GetWorld())
    {    
        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = this;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        FVector SpawnLocation = GetProjectileSpawnLocation();
        FRotator SpawnRotation ;

        // 컨트롤러의 CachedSkillRotation을 사용
        if (IWTPlayerControllerInterface* WTPC = Cast<IWTPlayerControllerInterface>(GetController()))
        {
            SpawnRotation.Pitch = WTPC->GetCachedSkillRemote().X;
            SpawnRotation.Roll = WTPC->GetCachedSkillRemote().Y;
            SpawnRotation.Yaw = WTPC->GetCachedSkillRemote().Z;

            SetActorRotation(SpawnRotation);
            UE_LOG(LogTemp, Warning, TEXT("ExecuteSkill (Server)- Using CachedSkillRotation from controller: %s"), *SpawnRotation.ToString());
        }


        UE_LOG(LogTemp, Warning, TEXT("Spawning projectile at location: %s, rotation: %s"),
            *SpawnLocation.ToString(), *SpawnRotation.ToString());

        AWTRicoSkillProjectile* SkillProjectile = World->SpawnActor<AWTRicoSkillProjectile>(
            AWTRicoSkillProjectile::StaticClass(), SpawnLocation, GetActorRotation(), SpawnParams);

        if (SkillProjectile)
        {
            UE_LOG(LogTemp, Warning, TEXT("RicoSkillProjectile spawned on server."));
            // ConfigureProjectile을 거치지 않고 직접 설정
            SkillProjectile->SetMaxRange(1000.f);
        }
        else
        {
            UE_LOG(LogTemp, Error, TEXT("Failed to spawn RicoSkillProjectile on server."));
        }
    }
}