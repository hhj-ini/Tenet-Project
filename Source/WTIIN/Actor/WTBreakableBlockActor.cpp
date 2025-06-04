#include "Actor/WTBreakableBlockActor.h"
#include "Kismet/GameplayStatics.h"
#include "Physics/WTCollision.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"
#include "PhysicsProxy/GeometryCollectionPhysicsProxy.h"
#include "Field/FieldSystem.h"
#include "Field/FieldSystemObjects.h"
#include "GameFramework/Character.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Interface/WTRestoreBlockInterface.h"
#include "Character/WTCharacterBase.h"
#include "Components/BoxComponent.h"
#include "Game/WTPlayerState.h"
#include "WTForcePortal.h"
#include "WTIIN.h"

TSet<TWeakObjectPtr<AWTBreakableBlockActor>> AWTBreakableBlockActor::InvalidActors;

AWTBreakableBlockActor::AWTBreakableBlockActor()
{
    bReplicates = true;
    SetReplicateMovement(true);
    SetReplicates(true);

    PrimaryActorTick.bCanEverTick = true;

    static ConstructorHelpers::FObjectFinder<UGeometryCollection> GCAsset(TEXT("/Game/WTIIN/Chaos/GC_WTBlock.GC_WTBlock"));
    if (GCAsset.Succeeded())
    {
        GeometryAsset = GCAsset.Object;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Block Geometry Collection Asset not found"));
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Damaged0(TEXT("/Game/WTIIN/Model/Actor/M_breakablewall.M_breakablewall"));
    if (Damaged0.Succeeded())
    {
        DamagedMaterial0 = Damaged0.Object;
    }   
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Damaged0 Material Asset not found"));
    }
    
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Damaged1(TEXT("/Game/WTIIN/Model/Actor/M_DamagedBreakableBlock1_Mat.M_DamagedBreakableBlock1_Mat"));
    if (Damaged1.Succeeded())
    {
        DamagedMaterial1 = Damaged1.Object;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Damaged1 Material Asset not found"));
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Damaged2(TEXT("/Game/WTIIN/Model/Actor/M_DamagedBreakableBlock2_Mat.M_DamagedBreakableBlock2_Mat"));
    if (Damaged2.Succeeded())
    {
        DamagedMaterial2 = Damaged2.Object;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Damaged2 Material Asset not found"));
    }

    bIsFrozen = false;

    BlockBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Block Box Collision Component"));
    BlockBox->SetupAttachment(RootComponent);
    BlockBox->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOR);
    BlockBox->SetCollisionResponseToChannel(CCHANNEL_WTREDTEAMPAWNCHANNEL, ECR_Overlap);
    BlockBox->SetCollisionResponseToChannel(CCHANNEL_WTBLUETEAMPAWNCHANNEL, ECR_Overlap);
    BlockBox->SetGenerateOverlapEvents(false);

    OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Overlap Box Collision Component"));
    OverlapBox->SetupAttachment(RootComponent);
    OverlapBox->SetCollisionObjectType(CCHANNEL_WTSKILLAREACHANNEL);
    OverlapBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    OverlapBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    OverlapBox->SetCollisionResponseToChannel(CCHANNEL_WTREDPROJECTILECHANNEL, ECR_Overlap);
    OverlapBox->SetCollisionResponseToChannel(CCHANNEL_WTBLUEPROJECTILECHANNEL, ECR_Overlap);
    OverlapBox->SetCollisionResponseToChannel(CCHANNEL_WTPORTALINDICATORCHANNEL, ECR_Overlap);
    OverlapBox->SetGenerateOverlapEvents(true);

    if (GeometryCollectionComponent)
    {
        RootComponent->SetCanEverAffectNavigation(false);
    }
}

void AWTBreakableBlockActor::BeginPlay()
{
    Super::BeginPlay();

    if (GeometryCollectionComponent)
    {
        // Geometry Collection Asset Load, physics option 켜기
        GeometryCollectionComponent->SetRestCollection(GeometryAsset);
        GeometryCollectionComponent->SetNotifyBreaks(true);
        GeometryCollectionComponent->SetSimulatePhysics(false);
        GeometryCollectionComponent->EnableClustering = true;
        GeometryCollectionComponent->SetNotifyRigidBodyCollision(true);

        // 충돌 프로필 설정
        BlockBox->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOR);
        
        GeometryCollectionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        GeometryCollectionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
        GeometryCollectionComponent->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
        GeometryCollectionComponent->SetCollisionResponseToChannel(CCHANNEL_WTREDTEAMPAWNCHANNEL, ECR_Overlap);
        GeometryCollectionComponent->SetCollisionResponseToChannel(CCHANNEL_WTBLUETEAMPAWNCHANNEL, ECR_Overlap);
        GeometryCollectionComponent->SetGenerateOverlapEvents(true);

        // 이벤트 바인드
        GeometryCollectionComponent->OnComponentBeginOverlap.AddDynamic(this, &AWTBreakableBlockActor::OnOverlapBegin);
        GeometryCollectionComponent->OnChaosBreakEvent.AddDynamic(this, &AWTBreakableBlockActor::OnBroken);

        BlockBox->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnBlockBoxHit);
        OverlapBox->OnComponentBeginOverlap.AddDynamic(this, &AWTBreakableBlockActor::OnOverlapBoxOverlapBegin);

        // Box Collision - Geometry Collection 사이즈 매핑
        const FBoxSphereBounds Bounds = GeometryCollectionComponent->Bounds;

        BlockBox->SetWorldLocation(Bounds.Origin);
        BlockBox->SetBoxExtent(Bounds.BoxExtent);
        OverlapBox->SetWorldLocation(Bounds.Origin);
        OverlapBox->SetBoxExtent(Bounds.BoxExtent);
    }

    BeginTime = GetWorld()->GetTimeSeconds();
}

void AWTBreakableBlockActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (Status == EBlockStatus::Restoring && !bIsFrozen)
    {
        UpdateRestore(DeltaTime);
    }
}

void AWTBreakableBlockActor::CapturePreBreakStates()
{
    InitialStates.Empty();

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const int32 NumParticles = Proxy->GetNumTransforms();
        for (int32 i = 0; i < NumParticles; ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));

            if (!Handle) continue;

            Handle->SetDisabled(false);

            FFragmentRestoreData State;
            State.TargetPosition = Handle->GetX();
            State.TargetRotation = Handle->GetR();
            InitialStates.Add(State);
        }
    }
}

void AWTBreakableBlockActor::CapturePostBreakStates()
{
    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const int32 NumParticles = Proxy->GetNumTransforms();
        for (int32 i = 0; i < NumParticles; ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));

            if (!Handle) continue;

            InitialStates[i].StartPosition = Handle->GetX();
            InitialStates[i].StartRotation = Handle->GetR();
        }
    }
}

void AWTBreakableBlockActor::DestroyActor()
{
    if (!GeometryCollectionComponent || Status != EBlockStatus::PendingBreak) return;

    UE_LOG(LogTemp, Warning, TEXT("DestroyActor"));

    BlockBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    BlockBox->SetCollisionResponseToAllChannels(ECR_Ignore);
    BlockBox->SetGenerateOverlapEvents(false);

    BlockBox->MarkRenderStateDirty();
    BlockBox->MarkRenderTransformDirty();

    BlockBox->DestroyComponent();

    BlockBox = nullptr;

    if (IsActorInvalid()) return;

    HitLocation.Z -= 80.f;
    GeometryCollectionComponent->SetSimulatePhysics(true);
    GeometryCollectionComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

    // 부수는 Field
    URadialFalloff* RadialFalloff = NewObject<URadialFalloff>();
    RadialFalloff->Magnitude = 5000000.f;
    RadialFalloff->Radius = 200.f;
    RadialFalloff->Position = GetActorLocation();
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_ExternalClusterStrain, nullptr, RadialFalloff);

    float Magnitude;
    if (bDescentSkill)
    {
        if (bDescentTeam == bDestroyedTeamFlag)
        {
            // 디센트와 파괴자가 같은 팀이면 빠르게
            Magnitude = 300.f;
        }
        else
        {
            // 디센트와 파괴자가 다른 팀이면 느리게
            Magnitude = 200.f;
        }
    }

    // 날리는 Field
    URadialVector* ExplosionField = NewObject<URadialVector>();
    ExplosionField->Magnitude = 250.f;
    ExplosionField->Position = HitLocation;
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_LinearVelocity, nullptr, ExplosionField);

    Status = EBlockStatus::Breaking;
    GetWorldTimerManager().SetTimer(DisableTimerHandle, this, &AWTBreakableBlockActor::ChangeStatusBroken, 1.5f, false);
    CapturePreBreakStates();
}

void AWTBreakableBlockActor::StartRestore()
{
    if (Status != EBlockStatus::Broken) return;
    UE_LOG(LogTemp, Warning, TEXT(">>> StartRestore"));

    PrepareRestoreHandles();

    Status = EBlockStatus::Restoring;
    CapturePostBreakStates();

    ActiveGeometry();
    RestoreElapsedTime = 0.f;
}

void AWTBreakableBlockActor::UpdateRestore(float DeltaTime)
{
    if (Status != EBlockStatus::Restoring) return;
    if (!IsValid(GeometryCollectionComponent)) return;

    RestoreElapsedTime += DeltaTime;
    
    float Alpha = FMath::Clamp(RestoreElapsedTime / RestoreDuration, 0.f, 1.f);

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        if (!Proxy) return;

        float EaseAlpha = FMath::InterpEaseIn(0.f, 1.f, Alpha, 2.5f);

        const int32 NumParticles = Proxy->GetNumTransforms();

        for (int32 i = 0; i < NumParticles; ++i)
        {
            if (!InitialStates.IsValidIndex(i)) continue;

            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));

            if (!Handle) continue;

            Handle->SetDisabled(false);

            const auto& State = InitialStates[i];
            FVector NewPos = FMath::Lerp(State.StartPosition, State.TargetPosition, EaseAlpha);
            FQuat NewRot = FQuat::Slerp(State.StartRotation, State.TargetRotation, EaseAlpha);

            Handle->SetX(NewPos);
            Handle->SetR(NewRot);

            Chaos::TRigidTransform<Chaos::FReal, 3> NewTransform(NewPos, NewRot);
            Handle->UpdateWorldSpaceState(NewTransform, Chaos::FVec3(0.f));
        }
    }

    if (RestoreElapsedTime >= RestoreDuration)
    {
        DestroyGeometry();
        SpawnNewActor();

        DestroyPortal();
        UE_LOG(LogTemp, Warning, TEXT("Restore Complete"));
        Destroy();
    }

    // 렌더링, 충돌 영역 갱신 (필수)
    GeometryCollectionComponent->MarkRenderTransformDirty();
    GeometryCollectionComponent->MarkRenderDynamicDataDirty();
}

void AWTBreakableBlockActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    UE_LOG(LogTemp, Warning, TEXT(">>> OnOverlapBegin - Geometry"));
    if (Status == EBlockStatus::Breaking || Status == EBlockStatus::Restoring)
    {
        if (!OtherActor || !OtherComp) return;

        ACharacter* OtherCharacter = Cast<ACharacter>(OtherActor);
        if (OtherCharacter)
        {
            if (LastAttacker)
            {
                bool AttackerTeam = LastAttacker->GetPlayerState<AWTPlayerState>()->GetTeam();
                bool MyTeam = OtherCharacter->GetPlayerState<AWTPlayerState>()->GetTeam();

                if (AttackerTeam != MyTeam)
                {
                    UE_LOG(LogTemp, Warning, TEXT("Fragment Damage Applied: %s"), *OtherActor->GetName());
                    UGameplayStatics::ApplyDamage(OtherActor, FragmentDamage, LastAttacker, this, UDamageType::StaticClass());
                }
            }
        }
    }
}

void AWTBreakableBlockActor::OnBlockBoxHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    const float CurrentTime = GetWorld()->GetTimeSeconds();

    // 얼리 리턴 조건
    if (OtherComp->GetCollisionObjectType() == ECC_WorldStatic) return;
    if (IsActorInvalid())
    {
        UE_LOG(LogTemp, Warning, TEXT(">>> OnBoxHit - BlockBox - Invalid Request"));
    }
    if (OtherActor == this || !OtherActor) return;
    if (CurrentTime - BeginTime < 0.5f) return;
    if (OtherActor->IsA(AWTBreakableBlockActor::StaticClass())) return;
    if (IWTRestoreBlockInterface* Interface = Cast<IWTRestoreBlockInterface>(OtherActor))
    {
        if (Interface && Interface->GetSkillType() == EWTSkillType::RicoSkill)
        {
            UE_LOG(LogTemp, Warning, TEXT(">>> OnBoxHit - RicoSkillProjectile"));
            return;
        }
    }

    HitLocation = Hit.Location;
    UE_LOG(LogTemp, Warning, TEXT(">>> OnBoxHit - BlockBox"));
    if (GeometryCollectionComponent)
    {
        const FBoxSphereBounds Bounds = GeometryCollectionComponent->Bounds;
        UE_LOG(LogTemp, Warning, TEXT("GCComponent BeginPlay - Name: %s, ID: %d, Bounds: %s, NumElems: %d"),
            *GetName(),
            GetUniqueID(),
            *Bounds.GetBox().ToString(),
            GeometryCollectionComponent->GetNumElements(FName("Transform"))
        );
    }
    
    if (Status == EBlockStatus::Unbroken)
    {
        // 캐릭터 충돌 처리
        if (AWTCharacterBase* OtherCharacter = Cast<AWTCharacterBase>(OtherActor))
        {
            // 만약에 OtherCharacter가 넉백중이면
            if (OtherCharacter->IsKnockback())
            {
                OtherCharacter->SetKnockback(false);
                ReserveDestroy();
                // 넉백중인 캐릭터의 팀 정보 얻어서 반대 팀 저장
                if (AWTPlayerState* State = Cast<AWTPlayerState>(OtherCharacter->GetPlayerState()))
                {
                    bDestroyedTeamFlag = ~State->GetTeam();
                    UE_LOG(LogTemp, Warning, TEXT("Destroyed by Team: %s"), bDestroyedTeamFlag ? TEXT("Red") : TEXT("Blue"));
                }
                return;
            }

            if (IWTRestoreBlockInterface* Interface = Cast<IWTRestoreBlockInterface>(OtherActor))
            {
                // 슬리가 스킬 사용중이라면
                if (Interface && Interface->GetSkillType() == EWTSkillType::SleySkill)  
                {
                    ReserveDestroy();
                    // 슬리의 팀 정보 저장
                    if (AWTPlayerState* State = Cast<AWTPlayerState>(OtherCharacter->GetPlayerState()))
                    {
                        bDestroyedTeamFlag = State->GetTeam();
                        UE_LOG(LogTemp, Warning, TEXT("Destroyed by Team: %s"), bDestroyedTeamFlag ? TEXT("Red") : TEXT("Blue"));
                    }
                }
                return;
            }
            else
            {
                return;
            }
        }

        // 파괴 카운트 누적 처리
        if (OtherActor->IsA(AWTBreakableBlockActor::StaticClass())) return;
        HitCount += 1;

        ACharacter* AttackChar = Cast<ACharacter>(OtherActor->GetOwner());
        if (AttackChar)
        {
            LastAttacker = AttackChar->GetController();
        }

        const FString ValidText = AWTBreakableBlockActor::IsActorInvalid() ? TEXT("True") : TEXT("False");
        UE_LOG(LogTemp, Warning, TEXT("[OnHit] This: %s | IsInvalid: %s"), *GetName(), *ValidText);

        if (HitCount > 2)
        {
            ReserveDestroy();
            // Projectile이면 Owner의 팀 정보 저장
            if (AWTProjectile* Projectile = Cast<AWTProjectile>(OtherActor))
            {
                if (AWTCharacterBase* CharacterBase = Cast<AWTCharacterBase>(Projectile->GetOwner()))
                {
                    if (AWTPlayerState* State = Cast<AWTPlayerState>(CharacterBase->GetPlayerState()))
                    {
                        bDestroyedTeamFlag = State->GetTeam();
                        UE_LOG(LogTemp, Warning, TEXT("Destroyed by Team: %s"), bDestroyedTeamFlag ? TEXT("Red") : TEXT("Blue"));
                    }
                }
            }
        }
        ChangeMaterial();
    }
}

void AWTBreakableBlockActor::OnOverlapBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    UE_LOG(LogTemp, Warning, TEXT(">>> OnOverlapBegin - OverlapBox"));
    if (Status == EBlockStatus::Broken)
    {
        if (IWTRestoreBlockInterface* Interface = Cast<IWTRestoreBlockInterface>(OtherActor))
        {
            if (Interface && Interface->GetSkillType() == EWTSkillType::RicoSkill)
            {
                StartRestore();
                UE_LOG(LogTemp, Warning, TEXT(">>> OnOverlapBegin - StartRestore"));
            }
        }
    }
}

void AWTBreakableBlockActor::OnBroken(const FChaosBreakEvent& BreakEvent)
{
    if (IsActorInvalid()) return;

    if (Status == EBlockStatus::Breaking || Status == EBlockStatus::Unbroken)
    {
        CapturePreBreakStates();
    }
    OverlapBox->SetCollisionResponseToChannel(CCHANNEL_WTPORTALINDICATORCHANNEL, ECR_Ignore);
}

void AWTBreakableBlockActor::PrepareRestoreHandles()
{
    if (!GeometryCollectionComponent) return;

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const int32 NumTransforms = Proxy->GetNumTransforms();

        const float InterpDuration = 2.f; // 보간 시간 (RestoreTimer와 일치시킬 것)

        for (int32 i = 0; i < NumTransforms; ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));

            if (!Handle || !InitialStates.IsValidIndex(i)) continue;

            // 1. 비활성화 해제
            Handle->SetDisabled(false);

            // 2. 질량 보정 (optional, 너무 작거나 큰 값은 정지 원인 가능성 있음)
            float ClampedMass = FMath::Clamp(Handle->M(), 1.f, 300.f);
            Handle->SetM(ClampedMass);

            // 3. 속도 보간 적용
            const FVector Start = Handle->GetX();
            const FVector Target = InitialStates[i].TargetPosition;

            const FVector Velocity = (Target - Start) / InterpDuration;
            Handle->SetV(Velocity);

            const FQuat StartRot = Handle->GetR();
            const FQuat TargetRot = InitialStates[i].TargetRotation;
            const FQuat DeltaRot = TargetRot * StartRot.Inverse();
            FVector Axis;
            float Angle;
            DeltaRot.ToAxisAndAngle(Axis, Angle);
            FVector AngularVelocity = Axis * (Angle / InterpDuration);

            Handle->SetW(AngularVelocity); // 각속도 설정
        }
    }
}

bool AWTBreakableBlockActor::IsActorInvalid()
{
    if (InvalidActors.Contains(this))
    {
        return true;
    }
    return false;
}

bool AWTBreakableBlockActor::IsBroken()
{
    if (Status == EBlockStatus::Broken) return true;
    return false;
}

void AWTBreakableBlockActor::SetFrozenStatus(bool IsFrozen)
{
    bIsFrozen = IsFrozen;

    UE_LOG(LogTemp, Log, TEXT("[WTBreakableBlock] %s → Frozen: %s"), *GetName(), IsFrozen ? TEXT("true") : TEXT("false"));
}

void AWTBreakableBlockActor::SetSpeedStatus(bool IsSpeedChanged)
{
    bDescentSkill = IsSpeedChanged;
}

void AWTBreakableBlockActor::SetDescentTeam(bool Team)
{
    bDescentTeam = Team;
}

void AWTBreakableBlockActor::DestroyGeometry()
{
    Status = EBlockStatus::Finished;

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const int32 NumTransforms = Proxy->GetNumTransforms();
        for (int32 i = 0; i < NumTransforms; ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));
            if (Handle)
            {
                Handle->SetDisabled(true);
            }
        }
    }
    GeometryCollectionComponent->SetVisibility(false, true);
    GeometryCollectionComponent->SetSimulatePhysics(false);
    GeometryCollectionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AWTBreakableBlockActor::SpawnNewActor()
{
    UE_LOG(LogTemp, Warning, TEXT(">>> SpawnNewActor Called."));

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    AWTBreakableBlockActor* NewBlock = GetWorld()->SpawnActor<AWTBreakableBlockActor>(GetClass(), GetActorTransform(), SpawnParams);

    if (!NewBlock)
    {
        UE_LOG(LogTemp, Error, TEXT(">>> Failed to spawn new actor!"));
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT(">>> New Actor Spawned: %s"), *NewBlock->GetName());
    }

    GeometryCollectionComponent->MarkRenderTransformDirty();
    GeometryCollectionComponent->MarkRenderDynamicDataDirty();
}

void AWTBreakableBlockActor::DisableGeometry()
{
    Status = EBlockStatus::Broken;
    // GeometryCollectionComponent->SetVisibility(false, true);

    GeometryCollectionComponent->MarkRenderStateDirty();
    GeometryCollectionComponent->MarkRenderTransformDirty();

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const int32 NumParticles = Proxy->GetNumTransforms();

        for (int32 i = 0; i < NumParticles; ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));

            if (!Handle) continue;

            Handle->SetDisabled(true);
            Handle->SetObjectStateLowLevel(Chaos::EObjectStateType::Static);
        }
    }
}

void AWTBreakableBlockActor::ActiveGeometry()
{
    if (!GeometryCollectionComponent) return;

    // GeometryCollectionComponent->SetVisibility(true, true);
    // GeometryCollectionComponent->SetSimulatePhysics(false);

    GeometryCollectionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    GeometryCollectionComponent->SetCollisionResponseToAllChannels(ECR_Overlap); // 필요한 채널만 선택도 가능

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const int32 NumParticles = Proxy->GetNumTransforms();

        for (int32 i = 0; i < NumParticles; ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));

            if (!Handle) continue;

            Handle->SetDisabled(false);
            Handle->SetObjectStateLowLevel(Chaos::EObjectStateType::Dynamic);
        }
    }
    OverlapBox->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Overlap);

    GeometryCollectionComponent->MarkRenderStateDirty();
    GeometryCollectionComponent->MarkRenderTransformDirty();
}

void AWTBreakableBlockActor::ChangeMaterial()
{
    UMaterialInterface* TargetMaterial = nullptr;

    switch (HitCount)
    {
    case 0: TargetMaterial = DamagedMaterial0; break;
    case 1: TargetMaterial = DamagedMaterial1; break;
    case 2: TargetMaterial = DamagedMaterial2; break;
    default: TargetMaterial = DamagedMaterial0; break;
    }

    if (TargetMaterial && GeometryCollectionComponent)
    {
        for (int32 i = 0; i < GeometryCollectionComponent->GetNumMaterials(); ++i)
        {
            GeometryCollectionComponent->SetMaterial(i, TargetMaterial);
        }
    }
}

void AWTBreakableBlockActor::ReserveDestroy()
{
    Status = EBlockStatus::PendingBreak;

    GetWorldTimerManager().SetTimer(DestroyTimerHandle, this, &AWTBreakableBlockActor::DestroyActor, 0.05f, false);
}

void AWTBreakableBlockActor::ChangeStatusBroken()
{
    Status = EBlockStatus::Broken;
    DisableGeometry();
}

float AWTBreakableBlockActor::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    UE_LOG(LogTemp, Warning, TEXT("TakeDamage"));
    if (Status == EBlockStatus::Unbroken)
    {
        HitCount += 1;

        if (HitCount > 2)
        {
            ReserveDestroy();
            if (AWTPlayerState* State = Cast<AWTPlayerState>(EventInstigator->PlayerState))
            {
                bDestroyedTeamFlag = State->GetTeam();
                UE_LOG(LogTemp, Warning, TEXT("Destroyed by Team: %s"), bDestroyedTeamFlag ? TEXT("Red") : TEXT("Blue"));
            }

            ChangeMaterial();
        }
    }
    return Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
}

void AWTBreakableBlockActor::DestroyPortal()
{
    if (!OverlapBox) return;

    TArray<AActor*> FoundActors;
    OverlapBox->GetOverlappingActors(FoundActors, AWTForcePortal::StaticClass());

    if (FoundActors.Num() > 0)
    {
        for (AActor* Actor : FoundActors)
        {
            if (!Actor) continue;
            UE_LOG(LogTemp, Warning, TEXT("  - Overlapping Actor: %s (Class: %s)"), *Actor->GetName(), *Actor->GetClass()->GetName());

            AWTForcePortal* Portal = Cast<AWTForcePortal>(Actor);
            if (Portal)
            {
                Portal->Destroy();
                UE_LOG(LogTemp, Warning, TEXT("Portal Destroyed"));
            }
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("  - Overlapping Actor: None"));
    }
}
