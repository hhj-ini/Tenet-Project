// Fill out your copyright notice in the Description page of Project Settings.


#include "WTCharacterSley.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"
#include "Engine/DamageEvents.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DrawDebugHelpers.h"
#include "TimerManager.h"
#include "GameFramework/Character.h" // ACharacter 사용을 위해
#include "GameFramework/GameStateBase.h"    // AGameStateBase 사용 위해
#include "Character/WTCharacterBase.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "Actor/WTBreakableBlockActor.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "Physics/WTCollision.h"
#include "Interface/WTInteractableByAttack.h"

AWTCharacterSley::AWTCharacterSley()
{
    // 스켈레탈 매쉬
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/WTIIN/Model/Sley/SM_Sley.SM_Sley'"));
    if (CharacterMeshRef.Object)
    {
        GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
    }

    // 애니메이션 블루프린트
    static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Game/WTIIN/Animation/Sley/ABP_Sley.ABP_Sley_C"));
    if (AnimInstanceClassRef.Class)
    {
        GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
    }

    // 애님 몽타주
    static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Sley/AM_SleyAttack.AM_SleyAttack'"));
    if (AttackMontageRef.Object)
    {
        AttackMontage = AttackMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Sley/AM_SleyDead.AM_SleyDead'"));
    if (DeadMontageRef.Object)
    {
        DeadMontage = DeadMontageRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<UAnimMontage> SkillMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Sley/AM_SleySkill.AM_SleySkill'"));
    if (SkillMontageRef.Object)
    {
        SkillActionMontage = SkillMontageRef.Object;

        // 새 애니메이션 길이로 SkillTime 업데이트 (애니메이션 재생 시간이 GetPlayLength()로 반환됨)
        SkillTime = SkillActionMontage->GetPlayLength();
    }

    // Niagara 시스템 로드
    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagAttackRef(
        TEXT("/Game/WTIIN/StylizedProjectileVFX_Pack/Effects/Wind/NS_Projectile_Wind.NS_Projectile_Wind")
    );
    if (NiagAttackRef.Succeeded())
    {
        MeleeAttackEffect = NiagAttackRef.Object;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to load Niagara attack effect for Tabi"));
    }

    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagSkillRef(
        TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile13.NS_Projectile13")
    );
    if (NiagSkillRef.Succeeded())
    {
        DashSkillEffect = NiagSkillRef.Object;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Failed to load Dash Skill effect for Tabi"));
    }

    // 사운드
    static ConstructorHelpers::FObjectFinder<USoundBase> AttackSoundRef(TEXT("/Game/WTIIN/Sound/Character/Sley/Sley_ATK.Sley_ATK"));
    if (AttackSoundRef.Succeeded())
    {
        AttackSound = AttackSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> SkillSoundRef(TEXT("/Game/WTIIN/Sound/Character/Sley/Sley_Skill.Sley_Skill"));
    if (SkillSoundRef.Succeeded())
    {
        SkillSound = SkillSoundRef.Object;
    }


    // 캐릭터 스텟 지정
    SelectedCharacter = FName("Sley");

    // 기본 돌진 값 설정 (에디터에서 수정 가능)
    DashDistance = 600.f; // 돌진 거리 (유닛)
    DashDuration = 0.2f;  // 돌진 시간 (초)

    KnockbackScale = 2000.f; // 충돌한 상대가 밀려나는 값

    // 애님 노티파이 설정
    SkillAnimNotifyTime = 0.465f;

    bIsDashing = false;

    bUseSkillJoystick = true;
    bUseSkillIndicator = false;
    bUseSkillAttackIndicator = true;

    // 공격 인디케이터 설정
    AttackIndicatorSpec.Shape = EIndicatorShape::Sector;

    SkillIndicatorSpec.Shape = EIndicatorShape::Rectangle;
    SkillIndicatorSpec.Width = 100.f;
    SkillIndicatorSpec.Depth = 330.f;
}

EWTSkillType AWTCharacterSley::GetSkillType()
{
    if (bIsDashing)
    {
        return EWTSkillType::SleySkill;
    }

    return EWTSkillType::None;
}

void AWTCharacterSley::BeginPlay()
{
    Super::BeginPlay();
}

void AWTCharacterSley::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 이펙트 Tick에서 따라다님. 나중에 최적화
    if (bIsDashing && DashEffectComponent)
    {
        FVector FollowLoc = GetActorLocation();
        DashEffectComponent->SetWorldLocation(FollowLoc);
    }

    // ActiveEffects 뒤에서부터 순회하며 이동 & 파괴 처리
    for (int32 i = ActiveEffects.Num() - 1; i >= 0; --i)
    {
        FAttackEffectState& Eff = ActiveEffects[i];
        if (!Eff.Component)
        {
            ActiveEffects.RemoveAt(i);
            continue;
        }

        // 한 프레임 이동량
        float Step = Eff.Speed * DeltaTime;

        // 위치 갱신
        FVector NewLoc = Eff.Component->GetComponentLocation() + Eff.Direction * Step;
        Eff.Component->SetWorldLocation(NewLoc);

        // 남은 거리 차감
        Eff.RemainingDistance -= Step;
        if (Eff.RemainingDistance <= 0.f)
        {
            // 다 쓰면 컴포넌트 제거
            Eff.Component->DestroyComponent();
            ActiveEffects.RemoveAt(i);
        }
    }
}

void AWTCharacterSley::Attack()
{
    Super::Attack();

    if (!bCanAttack) return;

    // 타이머로 딜레이 주기
    if (EffectDelay > 0.f)
    {
        GetWorld()->GetTimerManager().SetTimer(
            AttackEffectTimerHandle,
            this,
            &AWTCharacterSley::SpawnAttackEffect,
            EffectDelay,
            false
        );
    }
    else
    {
        SpawnAttackEffect();
    }
}

void AWTCharacterSley::AttackWithDirection(float AttackAngleDegrees)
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

void AWTCharacterSley::SpawnAttackEffect()
{
    if (!MeleeAttackEffect)
        return;

    // 스폰 위치 & 회전
    FVector SpawnLoc = GetActorLocation() + GetActorForwardVector() * 200.f;
    FRotator SpawnRot = GetActorRotation();

    // Niagara 컴포넌트 생성(월드에 독립 실행)
    UNiagaraComponent* Comp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
        GetWorld(),
        MeleeAttackEffect,
        SpawnLoc,
        SpawnRot
    );

    if (Comp)
    {
        // 상태 초기화 후 배열에 추가
        FAttackEffectState NewState;
        NewState.Component = Comp;
        NewState.RemainingDistance = AttackEffectMoveDistance;
        NewState.Speed = AttackEffectMoveSpeed;
        NewState.Direction = GetActorForwardVector();

        ActiveEffects.Add(MoveTemp(NewState));
    }
}

void AWTCharacterSley::PlayAttackEffect()
{
    GetWorld()->GetTimerManager().SetTimer(
        AttackEffectTimerHandle,
        this,
        &AWTCharacterSley::SpawnAttackEffect,
        EffectDelay,
        false
    );
}

//========================================================================================================================
// Sley Melee Attack Logic
//========================================================================================================================

void AWTCharacterSley::ApplySlowDebuffToTarget(AWTCharacterBase* Target, float SlowPercentage, float Duration)
{
    if (!Target)
        return;

    if (UCharacterMovementComponent* MoveComp = Target->GetCharacterMovement())
    {
        // 현재 이동 속도를 저장
        float OriginalSpeed = Target->Stat->GetBaseStat().MovementSpeed;	// 이 방법으로 수정
        // 슬로우 비율만큼 감소시킨 속도로 설정 (예: 10% 감소면 0.9배)
        float NewSpeed = OriginalSpeed * (1.0f - SlowPercentage);
        MoveComp->MaxWalkSpeed = NewSpeed;
        GetWorldTimerManager().ClearTimer(SlowTimerHandle);
        // Duration 후에 원래 속도로 복구하는 타이머 설정
        
        Target->GetWorld()->GetTimerManager().SetTimer(SlowTimerHandle, FTimerDelegate::CreateLambda([Target, OriginalSpeed]()
            {
                if (UCharacterMovementComponent* MoveCompInner = Target->GetCharacterMovement())
                {
                    MoveCompInner->MaxWalkSpeed = OriginalSpeed;
                }
            }), Duration, false);
    }
}

void AWTCharacterSley::AttackHitCheck()
{
    UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("AWTCharacterSley::MeleeAttackHitCheck"));
    // 공격 파라미터
    const float AttackRadius = 300.f;      // 외측 최대 거리 (XY 평면)
    const float InnerRadius = 50.f;          // 내측 최소 거리 (XY 평면)
    const float TotalFanAngle = 50.f;        // 전체 부채꼴 각도 (수평)
    const float HalfFanAngle = TotalFanAngle / 2.f;
    const float CosThreshold = FMath::Cos(FMath::DegreesToRadians(HalfFanAngle));
    const float HalfHeight = 100.f;          // 수직 방향 절반 높이 (예: 위아래 각각 100cm)

    const FVector MyLocation = GetActorLocation();
    const FVector Forward = GetActorForwardVector();
    // 수평 방향만 고려한 Forward (Z 성분 제거)
    FVector ForwardXY = FVector(Forward.X, Forward.Y, 0.f).GetSafeNormal();

    // SweepMultiByChannel을 사용해 AttackRadius를 가진 구체 내의 모든 대상 검색 (3D 검사)
    TArray<FHitResult> HitResults;
    FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SleyAttack), false, this);
    bool bHit = GetWorld()->SweepMultiByChannel(
        HitResults,
        MyLocation,
        MyLocation, // 시작과 끝이 동일하여 정적 오버랩 검사처럼 사용
        FQuat::Identity,
        CCHANNEL_WTACTION,   
        FCollisionShape::MakeSphere(AttackRadius),
        QueryParams
    );

    bool bAttackHitPawn = false; // 이번 공격에서 Pawn에 데미지를 적용했는지 여부

    // 각 Hit 결과에 대해 부채꼴 영역(수평: InnerRadius ~ AttackRadius, 지정 각도 내, 수직: ±HalfHeight)에 있으면 데미지 및 슬로우 효과 적용
    for (const FHitResult& Hit : HitResults)
    {
        AActor* OtherActor = Hit.GetActor();

        if (OtherActor)
        {
            UE_LOG(LogTemp, Warning, TEXT("    Hit Actor: %s (Class: %s)"), *OtherActor->GetName(), *OtherActor->GetClass()->GetName());
            FVector OtherLocation = OtherActor->GetActorLocation();

            // 수직 범위 검사: MyLocation.Z를 기준으로 ±HalfHeight 이내인지
            float ZDiff = FMath::Abs(OtherLocation.Z - MyLocation.Z);
            if (ZDiff > HalfHeight)
            {
                continue;
            }

            // XY 평면상의 차이 계산
            FVector ToOtherXY = FVector(OtherLocation.X - MyLocation.X, OtherLocation.Y - MyLocation.Y, 0.f);
            float HorizontalDistance = ToOtherXY.Size();
            if (HorizontalDistance < InnerRadius || HorizontalDistance > AttackRadius)
            {
                continue;
            }

            // 수평 각도 검사: 공격자의 ForwardXY와 OtherActor 방향의 XY 성분의 내적 비교
            FVector ToOtherXYNormalized = ToOtherXY.GetSafeNormal();
            float Dot = FVector::DotProduct(ForwardXY, ToOtherXYNormalized);
            if (Dot >= CosThreshold)
            {   // 최종 검사 통과. 충돌되었음.
                UE_LOG(LogTemp, Log, TEXT("Sley Attack Hit"));
                AWTCharacterBase* WTHitActor = Cast<AWTCharacterBase>(Hit.GetActor());
                AWTCharacterBase* OwnerActor = Cast<AWTCharacterBase>(Hit.GetActor()->GetOwner());
                IWTInteractableByAttack* Interface = Cast<IWTInteractableByAttack>(Hit.GetActor());
                
                float HitCheckTime = GetWorld()->GetGameState()->GetServerWorldTimeSeconds();
                bAttackHitPawn = true;
                if (WTHitActor)
                {   // 피격당한 액터가 캐릭터일 때
                    UE_LOG(LogTemp, Warning, TEXT("Character"));
                    if (WTHitActor->GetTeam() != this->GetTeam())
                    {
                        ServerRPCSleyAttackHit(Hit, HitCheckTime);
                    }
                }
                else if (OwnerActor)
                {   // 피격당한 액터가 캐릭터가 아닐 때, 액터의 오너의 팀정보 검사.
                    UE_LOG(LogTemp, Warning, TEXT("NonCharacter"));

                    if (OwnerActor->GetTeam() != this->GetTeam())
                    {
                        ServerRPCAttackHit(Hit, HitCheckTime);
                    }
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
    }

#if ENABLE_DRAW_DEBUG
    {
        // 디버그: 부채꼴 영역(원기둥의 일부)을 수평(XY) 평면의 top과 bottom 두 개의 호(arc)로 그리고, 경계선을 수직선으로 표시합니다.
        FColor SectorColor = bAttackHitPawn ? FColor::Green : FColor::Red;
        const int32 Segments = 20;
        float TopZ = MyLocation.Z + HalfHeight;
        float BottomZ = MyLocation.Z - HalfHeight;

        // 외측 경계(호)를 그리기: XY 평면에서 AttackRadius를 가지는 호, top과 bottom 각각
        for (int32 i = 0; i < Segments; i++)
        {
            float Angle0 = FMath::Lerp(-HalfFanAngle, HalfFanAngle, (float)i / Segments);
            float Angle1 = FMath::Lerp(-HalfFanAngle, HalfFanAngle, (float)(i + 1) / Segments);
            FRotator Rot0 = FRotator(0.f, Angle0, 0.f);
            FRotator Rot1 = FRotator(0.f, Angle1, 0.f);
            FVector Dir0 = Rot0.RotateVector(ForwardXY);
            FVector Dir1 = Rot1.RotateVector(ForwardXY);

            FVector TopPointA = MyLocation + Dir0 * AttackRadius; TopPointA.Z = TopZ;
            FVector TopPointB = MyLocation + Dir1 * AttackRadius; TopPointB.Z = TopZ;
            DrawDebugLine(GetWorld(), TopPointA, TopPointB, SectorColor, false, 2.f, 0, 2.f);

            FVector BottomPointA = MyLocation + Dir0 * AttackRadius; BottomPointA.Z = BottomZ;
            FVector BottomPointB = MyLocation + Dir1 * AttackRadius; BottomPointB.Z = BottomZ;
            DrawDebugLine(GetWorld(), BottomPointA, BottomPointB, SectorColor, false, 2.f, 0, 2.f);
        }

        // 좌측 및 우측 경계(외측과 내측)를 수직선으로 그리기
        FRotator LeftRot = FRotator(0.f, HalfFanAngle, 0.f);
        FRotator RightRot = FRotator(0.f, -HalfFanAngle, 0.f);
        FVector LeftDir = LeftRot.RotateVector(ForwardXY);
        FVector RightDir = RightRot.RotateVector(ForwardXY);

        FVector OuterLeftTop = MyLocation + LeftDir * AttackRadius; OuterLeftTop.Z = TopZ;
        FVector OuterLeftBottom = MyLocation + LeftDir * AttackRadius; OuterLeftBottom.Z = BottomZ;
        FVector OuterRightTop = MyLocation + RightDir * AttackRadius; OuterRightTop.Z = TopZ;
        FVector OuterRightBottom = MyLocation + RightDir * AttackRadius; OuterRightBottom.Z = BottomZ;
        DrawDebugLine(GetWorld(), OuterLeftTop, OuterLeftBottom, SectorColor, false, 2.f, 0, 2.f);
        DrawDebugLine(GetWorld(), OuterRightTop, OuterRightBottom, SectorColor, false, 2.f, 0, 2.f);

        // 내측 경계 수직선 (노란색)
        FVector InnerLeftTop = MyLocation + LeftDir * InnerRadius; InnerLeftTop.Z = TopZ;
        FVector InnerLeftBottom = MyLocation + LeftDir * InnerRadius; InnerLeftBottom.Z = BottomZ;
        FVector InnerRightTop = MyLocation + RightDir * InnerRadius; InnerRightTop.Z = TopZ;
        FVector InnerRightBottom = MyLocation + RightDir * InnerRadius; InnerRightBottom.Z = BottomZ;
        DrawDebugLine(GetWorld(), InnerLeftTop, InnerLeftBottom, FColor::Yellow, false, 2.f, 0, 2.f);
        DrawDebugLine(GetWorld(), InnerRightTop, InnerRightBottom, FColor::Yellow, false, 2.f, 0, 2.f);

        // 상하 경계를 연결하는 선 (선택 사항)
        DrawDebugLine(GetWorld(), OuterLeftTop, InnerLeftTop, FColor::White, false, 2.f, 0, 2.f);
        DrawDebugLine(GetWorld(), OuterRightTop, InnerRightTop, FColor::White, false, 2.f, 0, 2.f);
        DrawDebugLine(GetWorld(), OuterLeftBottom, InnerLeftBottom, FColor::White, false, 2.f, 0, 2.f);
        DrawDebugLine(GetWorld(), OuterRightBottom, InnerRightBottom, FColor::White, false, 2.f, 0, 2.f);

        //FColor SphereColor = bHit ? FColor::Green : FColor::Red;
        //DrawDebugSphere(GetWorld(), MyLocation, AttackRadius, 12, SphereColor, false, 5.0f);
    }
#endif
}

//========================================================================================================================
// Sley Skill Logic
//========================================================================================================================

void AWTCharacterSley::ExecuteSkill()
{
    if (bIsDashing)
    {
        UE_LOG(LogTemp, Warning, TEXT("ExecuteSkill ignored: already dashing"));
        return;
    }

    // 혹시 남아있던 이전 FX가 있으면 선제 정리
    if (DashEffectComponent)
    {
        DashEffectComponent->DeactivateImmediate();
        DashEffectComponent->DestroyComponent();
        DashEffectComponent = nullptr;
    }

    // 돌진 시작 전에 dashing 플래그 설정
    bIsDashing = true;

    // 돌진 중에는 바라보기 입력을 무시
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->SetIgnoreLookInput(true);
    }

    //GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
    GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Flying);

    // 컨트롤러에 동기화된 회전값 사용하기
    if (IWTPlayerControllerInterface* WTPC = Cast<IWTPlayerControllerInterface>(GetController()))
    {
        // X=Pitch, Y=Roll, Z=Yaw 순서로 저장된 원격 회전값을 FRotator로 변환
        FVector Cached = WTPC->GetCachedSkillRemote();
        FRotator SkillRot(Cached.X, Cached.Z, Cached.Y);

        // 액터 회전에도 반영 (필요시)
        SetActorRotation(SkillRot);

        // 돌진 방향은 이 회전의 Forward 벡터로
        DashRotation = SkillRot;

        if (AController* Ctrl = GetController())
        {
            Ctrl->SetControlRotation(DashRotation);
        }

        UE_LOG(LogTemp, Warning,
            TEXT("Sley ExecuteSkill - Using CachedSkillRotation from controller: %s"),
            *SkillRot.ToString());
    }
    else
    {
        DashRotation = GetActorRotation();
    }

    FVector DashDirection = DashRotation.Vector();

    // 필요한 속도 = 거리 / 지속시간
    float DashSpeed = DashDistance / DashDuration;

    // LaunchCharacter를 사용하여 돌진 효과 적용
    LaunchCharacter(DashDirection * DashSpeed, true, true);

    // 대쉬 이펙트 부착
    if (DashSkillEffect)
    {
        FVector SpawnLoc = GetActorLocation();
        FRotator SpawnRot = DashRotation;
        SpawnRot.Yaw += 180.f;

        DashEffectComponent = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(),
            DashSkillEffect,
            SpawnLoc,
            SpawnRot
        );

        if (DashEffectComponent)
        {
            // 이펙트가 자체적으로 끝나면 스스로 사라지게
            DashEffectComponent->SetAutoDestroy(true);

            float StartTime = 0.35f; // 0.35초 지점부터 시작
            float DeltaTime = GetWorld()->GetDeltaSeconds();

            int32 Steps = FMath::RoundToInt(StartTime / DeltaTime);
            DashEffectComponent->AdvanceSimulation(Steps, DeltaTime);

            UE_LOG(LogTemp, Warning, TEXT("Dash Effect advanced by %f seconds"), StartTime);
        }
    }

    // 돌진 지속시간 후, 이동 정지 및 dashing 플래그 해제
    FTimerHandle StopDashHandle;
    GetWorldTimerManager().SetTimer(StopDashHandle, this, &AWTCharacterSley::StopDashing, DashDuration, false);

    UE_LOG(LogTemp, Log, TEXT("Sley executed dash: Distance=%f, Duration=%f, Speed=%f"), 
        DashDistance, DashDuration, DashSpeed);
}

void AWTCharacterSley::StopDashing()
{
    bIsDashing = false;

    // 돌진이 끝나면 바라보기 입력 복구
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        PC->SetIgnoreLookInput(false);
    }

    if (AController* Ctrl = GetController())
    {
        Ctrl->SetControlRotation(DashRotation);
    }

    // 움직임 복원
    if (GetCharacterMovement())
    {
        GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
    }

    // 대쉬 끝나면 이펙트 제거
    if (DashEffectComponent)
    {
        DashEffectComponent->DeactivateImmediate();
        DashEffectComponent->DestroyComponent();
        DashEffectComponent = nullptr;
    }
}

// 돌진 중 충돌 시 호출되는 함수: 다른 플레이어 캐릭터(APawn)와 충돌하면 knockback 효과 적용
void AWTCharacterSley::NotifyHit(
    UPrimitiveComponent* MyComp, AActor* Other,
    UPrimitiveComponent* OtherComp, bool bSelfMoved,
    FVector HitLocation, FVector HitNormal,
    FVector NormalImpulse, const FHitResult& Hit)
{
    Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

    // 돌진 중이고, 자신이 아닌 다른 Pawn과 충돌한 경우
    if (bIsDashing && Other && Other != this && Other->IsA(APawn::StaticClass()))
    {
        if (Other->IsA(APawn::StaticClass()))
        {
            AWTCharacterBase* OtherCharacter = Cast<AWTCharacterBase>(Other);
            if (OtherCharacter)
            {
                // 슬리의 진행 방향으로 KnockbackScale 크기의 속도를 부여하여 knockback 효과 적용
                FVector KnockbackVelocity = GetActorForwardVector() * KnockbackScale;
                OtherCharacter->LaunchCharacter(KnockbackVelocity, true, true);

                // 넉백 플래그 설정
                OtherCharacter->SetKnockback(true);
                // 1초 후 해제
                AWTCharacterBase* OtherCharacterBase = Cast<AWTCharacterBase>(OtherCharacter);
                FTimerHandle TimerHandle;
                OtherCharacter->GetWorldTimerManager().SetTimer(TimerHandle, OtherCharacter, &AWTCharacterBase::ResetKnockbackFlag, 1.f, false);

                UE_LOG(LogTemp, Log, TEXT("Knockback applied to %s with velocity %s"),
                    *OtherCharacter->GetName(), *KnockbackVelocity.ToString());
            }
        }
    }
}

void AWTCharacterSley::ServerRPCSleyAttackHit_Implementation(const FHitResult& HitResult, float HitCheckTime)
{   // 이동속도 감소 디버프 부여 위해 슬리 전용 RPC 생성. 맞은 액터가 캐릭터일 경우 호출됨.
    float AcceptCheckDistance = this->Stat->GetTotalStat().AttackRange * 100;
    UE_LOG(LogTemp, Log, TEXT("Accept Distance : %f"), AcceptCheckDistance);

    AActor* HitActor = HitResult.GetActor();
    if (::IsValid(HitActor))
    {
        const FVector HitLocation = HitResult.Location;
        const FBox HitBox = HitActor->GetComponentsBoundingBox();
        const FVector ActorBoxCenter = (HitBox.Min + HitBox.Max) * 0.5f;
        UE_LOG(LogTemp, Log, TEXT("Dist : %f"), FVector::Dist(HitLocation, ActorBoxCenter));
        if (FVector::Dist(HitLocation, ActorBoxCenter) <= (AcceptCheckDistance + 10.0f))
        {
            // 최종 확인 후 데미지를 전달하는 함수
            AttackHitConfirm(HitActor, HitResult);

            if (AWTCharacterBase* HitCharacter = Cast<AWTCharacterBase>(HitActor))
            {
                HitCharacter->ClientRPCSleyAttackEffect();
                ApplySlowDebuffToTarget(HitCharacter, 0.5f, 10.0f); // 디버깅 위해서 임의로 수치 설정. 추후 수정 필요.
            }
        }
        else
        {   // 치팅 가능성 존재
            UE_LOG(LogTemp, Warning, TEXT("%s"), TEXT("HitTest Rejected!"));
        }
    }
}