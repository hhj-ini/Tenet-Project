// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterPlayable/WTCharacterSig.h"
#include "ActorProjectile/WTProjectileSig.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "Character/WTCharacterBase.h"

AWTCharacterSig::AWTCharacterSig()
{
    // 스켈레탈 매쉬
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/WTIIN/Model/Sig/SM_Sig.SM_Sig'"));
    if (CharacterMeshRef.Object)
    {
        GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
    }

    // 애니메이션 블루프린트
    static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Game/WTIIN/Animation/Sig/ABP_Sig.ABP_Sig_C"));
    if (AnimInstanceClassRef.Class)
    {
        GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
    }

    // 애님 몽타주
    static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Sig/AM_SigAttack.AM_SigAttack'"));
    if (AttackMontageRef.Object)
    {
        AttackMontage = AttackMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Sig/AM_SigDead.AM_SigDead'"));
    if (DeadMontageRef.Object)
    {
        DeadMontage = DeadMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> SkillMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Sig/AM_SigSkill.AM_SigSkill'"));
    if (SkillMontageRef.Object)
    {
        SkillActionMontage = SkillMontageRef.Object;

        // 새 애니메이션 길이로 SkillTime 업데이트 (애니메이션 재생 시간이 GetPlayLength()로 반환됨)
        SkillTime = SkillActionMontage->GetPlayLength();
    }

    // 사운드
    static ConstructorHelpers::FObjectFinder<USoundBase> AttackSoundRef(TEXT("/Game/WTIIN/Sound/Character/Sig/Sig_ATK.Sig_ATK"));
    if (AttackSoundRef.Succeeded())
    {
        AttackSound = AttackSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> SkillSoundRef(TEXT("/Game/WTIIN/Sound/Character/Sig/Sig_Skill.Sig_Skill"));
    if (SkillSoundRef.Succeeded())
    {
        SkillSound = SkillSoundRef.Object;
    }

    // 캐릭터 스텟 지정
    SelectedCharacter = FName("Sig");

    // 스킬 애님 노티파이 설정
    SkillAnimNotifyTime = 0.932f;

    // 투사체 설정
    ProjectileClass = AWTProjectileSig::StaticClass();

    // 공격 인디케이터 사용
    bUseTargetIndicator = true;

    TargetIndicatorRange = 700.f; // AttackRange == 7
}

void AWTCharacterSig::AttackHitCheck()
{
    // 여기를 로컬에서 계산한 다음에 다른 플레이어들한테 전달해줘야 됨.
    FVector TargetLocation;

    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (IWTPlayerControllerInterface* MyPC = Cast<IWTPlayerControllerInterface>(PC))
        {
            TargetLocation = MyPC->GetFinalAttackIndicatorLocation();
            UE_LOG(LogTemp, Log, TEXT("AttackHitCheck SetTargetLocation"));
        }
    }

    float NewLocationDistance = FVector::Dist(TargetLocation, GetActorLocation());
    float AllowedRange = Stat->GetBaseStat().AttackRange * 100.0f; // 테이블에 100cm 단위로 저장

    // 설정한 범위보다 멀다면 아무것도 하지 않기
    if (NewLocationDistance > AllowedRange)
    {   
        return;
    }
    ServerRPCSigAttack(TargetLocation);
}

void AWTCharacterSig::ServerRPCSigAttack_Implementation(FVector_NetQuantize IndicatorLocation)
{   
    // CharacterBase에서는 SpawnProjectile() 호출.
    if (this->ProjectileClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("ServerRPCSigAttack - SigAttackHitCheck: %s"), *IndicatorLocation.ToString());
        //UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
        FActorSpawnParameters SpawnParams;
        SpawnParams.Owner = this;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        SpawnParams.bDeferConstruction = true;  // 지연 생성 설정 

        // 오프셋이 적용된 발사체 스폰 위치를 가져옴
        FVector SpawnLocation = this->GetProjectileSpawnLocation();

        AActor* SpawnedProjectile = GetWorld()->SpawnActor<AActor>(
            this->ProjectileClass,
            SpawnLocation,
            this->GetActorRotation(),
            SpawnParams
        );

        if (SpawnedProjectile)
        {
            UE_LOG(LogTemp, Warning, TEXT("Spawned Projectile Owner: %s"), *SpawnedProjectile->GetOwner()->GetName());
            AWTProjectile* MyProjectile = Cast<AWTProjectile>(SpawnedProjectile);
            if (MyProjectile)
            {
                ConfigureProjectile(MyProjectile);
                AWTProjectileSig* MySigProjectile = Cast<AWTProjectileSig>(MyProjectile);
                // Indicator Location 초기화
                if (MySigProjectile)
                {
                    MySigProjectile->SetTargetLocation(IndicatorLocation);
                    MySigProjectile->FinishSpawning(FTransform(this->GetActorRotation(), SpawnLocation));
                    // 지연 생성 완료 함수 호출.
                }
            }
        }
    }
}

bool AWTCharacterSig::ServerRPCSigAttack_Validate(FVector_NetQuantize IndicatorLocation)
{
    // 인자로 들어온 위치가, Sig의 AttackRange를 넘으면 false. 아니면 true.
    float NewLocationDistance = FVector::Dist(IndicatorLocation, GetActorLocation());
    float AllowedRange = Stat->GetBaseStat().AttackRange * 100.0f; // 테이블에 100cm 단위로 저장
    if (NewLocationDistance <= AllowedRange)
    {
        return true;
    }
    else
    {
        return false;
    }
}