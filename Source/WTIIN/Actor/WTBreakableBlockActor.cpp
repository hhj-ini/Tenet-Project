
#include "Actor/WTBreakableBlockActor.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"
#include "PhysicsProxy/GeometryCollectionPhysicsProxy.h"
#include "Field/FieldSystem.h"
#include "Field/FieldSystemObjects.h"

#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Components/BoxComponent.h"

#include "Physics/WTCollision.h"
#include "Game/WTPlayerState.h"
#include "Character/WTCharacterBase.h"
#include "Interface/WTRestoreBlockInterface.h"
#include "WTForcePortal.h"
#include "WTIIN.h"
#include "Net/UnrealNetwork.h"
#include "Engine/DamageEvents.h"
#include "EngineUtils.h"
#include "Components/PrimitiveComponent.h"
#include "Actor/WTBALocationIndicator.h"
#include "DrawDebugHelpers.h"

TSet<TWeakObjectPtr<AWTBreakableBlockActor>> AWTBreakableBlockActor::InvalidActors;

AWTBreakableBlockActor::AWTBreakableBlockActor()
{
    bReplicates = true;
    SetReplicateMovement(true);
    
    RootComponent->SetCanEverAffectNavigation(false);

    // tick management
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = false;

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

    //static ConstructorHelpers::FObjectFinder<UChaosPhysicalMaterial> ChaosMatObj(TEXT("/Game/WTIIN/Chaos/WTPhysicsMaterial.WTPhysicsMaterial"));
    //if (ChaosMatObj.Succeeded())
    //{
    //    UChaosPhysicalMaterial* ChaosMaterial = ChaosMatObj.Object;
    //}

    bIsFrozen = false;

    BlockBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Block Box Collision Component"));
    BlockBox->SetupAttachment(RootComponent);
    BlockBox->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOR);
    BlockBox->SetGenerateOverlapEvents(false);

    OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Overlap Box Collision Component"));
    OverlapBox->SetupAttachment(RootComponent);
    OverlapBox->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOROVERLAP);
    OverlapBox->SetGenerateOverlapEvents(true);

    // Indicator
    Indicator = CreateDefaultSubobject<UChildActorComponent>(TEXT("BA Location Indicator"));
    Indicator->SetupAttachment(RootComponent);
    Indicator->SetChildActorClass(AWTBALocationIndicator::StaticClass());

    HitCount = 0;
}

void AWTBreakableBlockActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AWTBreakableBlockActor, HitCount);
    DOREPLIFETIME(AWTBreakableBlockActor, HitLocation);
}

void AWTBreakableBlockActor::BeginPlay()
{
    Super::BeginPlay();

    if (GeometryCollectionComponent)
    {
        // Geometry Collection Asset Load, physics option 세팅
        GeometryCollectionComponent->SetRestCollection(GeometryAsset);
        GeometryCollectionComponent->SetNotifyBreaks(true);
        GeometryCollectionComponent->SetSimulatePhysics(true);
        GeometryCollectionComponent->EnableClustering = true;
        GeometryCollectionComponent->SetNotifyRigidBodyCollision(true);

        // 충돌 프로필 설정
        GeometryCollectionComponent->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTORGEOMETRY);
        GeometryCollectionComponent->SetGenerateOverlapEvents(true);

        // 이벤트 바인드
        if (HasAuthority())
        {
            GeometryCollectionComponent->OnComponentBeginOverlap.AddDynamic(this, &AWTBreakableBlockActor::OnOverlapBegin);
            BlockBox->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnBlockBoxHit);
            // 추가함
            GeometryCollectionComponent->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnGeometryCollectionHit);
        }
        GeometryCollectionComponent->OnChaosBreakEvent.AddDynamic(this, &AWTBreakableBlockActor::OnBroken);
        
        OverlapBox->OnComponentBeginOverlap.AddDynamic(this, &AWTBreakableBlockActor::OnOverlapBoxOverlapBegin);

        // Box Collision - Geometry Collection 사이즈 매핑
        const FBoxSphereBounds Bounds = GeometryCollectionComponent->Bounds;

        BlockBox->SetWorldLocation(Bounds.Origin);
        BlockBox->SetBoxExtent(Bounds.BoxExtent);
        OverlapBox->SetWorldLocation(Bounds.Origin);
        OverlapBox->SetBoxExtent(Bounds.BoxExtent);

        // Indicator Size 매핑
        AWTBALocationIndicator* BAIndicator = Cast<AWTBALocationIndicator>(Indicator->GetChildActor());
        if (BAIndicator)
        {
            BAIndicator->MappingSizeToBA(GetGeometryCollectionComponent());
        }

        if (HasAuthority() && OverlapBox && BlockBox)
        {
            UE_LOG(LogWTNetwork, Log, TEXT("HasAuthority && Geometry valid"));
        }
    }
    BeginTime = GetWorld()->GetTimeSeconds();
    
    // 블럭에 끼인 캐릭터가 있다면 꺼내기
    // To do : Rewind 중인지 검사하는 로직 필요
    PushCharacterOut();
}

void AWTBreakableBlockActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (Status == EBlockStatus::Restoring && !bIsFrozen)
    {
        UpdateRestore(DeltaTime);
    }
}

void AWTBreakableBlockActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorld()->GetTimerManager().ClearAllTimersForObject(this);

    Super::EndPlay(EndPlayReason);
}

void AWTBreakableBlockActor::OnRep_HitCount()
{
    UE_LOG(LogWTNetwork, Log, TEXT("%s - HitCount : %d"), Log_GetFuncName, HitCount);
    // 파괴 카운트 누적 처리
    if (HitCount > 2) ReserveDestroy();

    ChangeMaterial();
}

void AWTBreakableBlockActor::CapturePreBreakStates()
{
    InitialStates.Empty();

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const int32 NumParticles = Proxy->GetNumTransforms();
        if (HasAuthority())
        {
            UE_LOG(LogWTNetwork, Log, TEXT("%s - Proxy OK / num : %d"), Log_GetFuncName, NumParticles);
        }

        for (int32 i = 0; i < NumParticles; ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));

            if (!Handle)
            {
                UE_LOG(LogWTNetwork, Log, TEXT("%s - Handle Null"), Log_GetFuncName);
                continue;
            }
            Handle->SetDisabled(false);
            Handle->SetM(1.f);

            FFragmentRestoreData State;
            State.TargetPosition = Handle->GetX();
            State.TargetRotation = Handle->GetR();
            InitialStates.Add(State);
            if (HasAuthority())
            {
                UE_LOG(LogWTNetwork, Log, TEXT("%s - %d - Server"), Log_GetFuncName, i);
            }
            else
            {
                UE_LOG(LogWTNetwork, Log, TEXT("%s - %d - Client"), Log_GetFuncName, i);
            }
            
        }

        if (HasAuthority())
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("%s - Server"), Log_GetFuncName);
        }
        else
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("%s - Client"), Log_GetFuncName);
        }
    }
}

void AWTBreakableBlockActor::CapturePostBreakStates()
{
    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const int32 NumParticles = Proxy->GetNumTransforms();
        UE_LOG(LogWTNetwork, Log, TEXT("%s - Proxy OK / num : %d"), Log_GetFuncName, NumParticles);
        
        for (int32 i = 0; i < NumParticles; ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));

            if (!Handle)
            {
                UE_LOG(LogWTNetwork, Log, TEXT("%s - Handle Null"), Log_GetFuncName);
                continue;
            }

            if (InitialStates.IsValidIndex(i))
            {
                InitialStates[i].StartPosition = Handle->GetX();
                InitialStates[i].StartRotation = Handle->GetR();

                
                if (HasAuthority())
                {
                    UE_LOG(LogWTNetwork, Log, TEXT("%s - %d - Server"), Log_GetFuncName, i);
                }
                else
                {
                    UE_LOG(LogWTNetwork, Log, TEXT("%s - %d - Client"), Log_GetFuncName, i);
                }
            }
        }

        if (HasAuthority())
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("%s - Server"), Log_GetFuncName);
        }
        else
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("%s - Client"), Log_GetFuncName);
        }
    }
}

void AWTBreakableBlockActor::DestroyActor()
{
    if (!GeometryCollectionComponent || Status != EBlockStatus::PendingBreak) return;

    UE_LOG(LogWTOrderCheck, Warning, TEXT("DestroyActor - ID: %d"), GetUniqueID());
    
    if (BlockBox)
    {
        BlockBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        BlockBox->SetCollisionResponseToAllChannels(ECR_Ignore);
        BlockBox->SetGenerateOverlapEvents(false);

       /* BlockBox->DestroyComponent();
        BlockBox = nullptr;*/

        if (HasAuthority())
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("DestroyActor - Server"));
        }
        else
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("DestroyActor - Client"));
        }
    }

    UE_LOG(LogWTOrderCheck, Log, TEXT("%s - HitLocation : %f, %f"), Log_GetFuncName, HitLocation.X, HitLocation.Y);
    
    HitLocation.Z -= 80.f;
    GeometryCollectionComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

    // 부수는 Field
    URadialFalloff* RadialFalloff = NewObject<URadialFalloff>();
    RadialFalloff->Magnitude = 5000000.f;
    RadialFalloff->Radius = 200.f;
    RadialFalloff->Position = GetActorLocation();
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_ExternalClusterStrain, nullptr, RadialFalloff);

    float Magnitude = 250.f;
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
    ExplosionField->Magnitude = Magnitude;
    ExplosionField->Position = HitLocation;
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_LinearVelocity, nullptr, ExplosionField);

    // GeometryCollectionComponent->SetGenerateOverlapEvents(false);

    Status = EBlockStatus::Breaking;
    
    GetWorldTimerManager().SetTimer(DisableTimerHandle, this, &AWTBreakableBlockActor::ChangeStatusBroken, 1.5f, false);

    CreateOverlapVolume();

    // 파괴되었다고 알림 (튜토리얼용)
    OnTargetActorDestroyed.Broadcast(this);
}

void AWTBreakableBlockActor::StartRestore()
{
    if (HasAuthority())
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Server"), Log_GetFuncName);
    }
    else
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Client"), Log_GetFuncName);
    }
    UE_LOG(LogWTNetwork, Warning, TEXT("%s"), Log_GetFuncName);
    if (Status != EBlockStatus::Broken) return;
    UE_LOG(LogTemp, Warning, TEXT(">>> StartRestore"));

    PrepareRestoreHandles();

    Status = EBlockStatus::Restoring;
    SetActorTickEnabled(true);
    CapturePostBreakStates();

    ActiveGeometry();
    RestoreElapsedTime = 0.f;
    // 복원 시 맞으면 즉사하도록 변경
    FragmentDamage = 3000.f;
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
        CompleteRestore();
    }

    // 렌더링, 충돌 영역 갱신 (필수)
    GeometryCollectionComponent->MarkRenderTransformDirty();
    GeometryCollectionComponent->MarkRenderDynamicDataDirty();
}

void AWTBreakableBlockActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    UE_LOG(LogTemp, Warning, TEXT(">>> OnOverlapBegin - Geometry"));
}

void AWTBreakableBlockActor::OnGeometryCollectionHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
}

void AWTBreakableBlockActor::PushCharacterOut()
{
    UWorld* World = GetWorld();
    if (!World) return;

    FBox GCBox = GeometryCollectionComponent->Bounds.GetBox();

    for (TActorIterator<ACharacter> It(World); It; ++It)
    {
        ACharacter* Character = *It;
        if (!Character) return;

        UCapsuleComponent* Capsule = Character->GetCapsuleComponent();
        if (!Capsule) return;

        FBox CapsuleBox = Capsule->Bounds.GetBox();

        if (GCBox.Intersect(CapsuleBox))
        {
            FVector SafeLocation;
            if (FindSafeTeleportLocation(Character, SafeLocation))
            {
                Character->SetActorLocation(SafeLocation, false, nullptr, ETeleportType::TeleportPhysics);
            }
        }
    }

}

bool AWTBreakableBlockActor::FindSafeTeleportLocation(ACharacter* Character, FVector& OutLocation)
{
    if (!Character || !GetWorld()) return false;

    UWorld* World = GetWorld();
    UCapsuleComponent* Capsule = Character->GetCapsuleComponent();
    if (!Capsule) return false;

    const FVector CurrentLocation = Character->GetActorLocation();

    // 탐색 설정
    const float SearchRadius = 500.0f;       // 최대 탐색 반경
    const float SearchIncrement = 50.0f;     // 탐색 거리 간격
    const int32 NumSearchRays = 16;          // 주변을 탐색할 방향의 수
    const float CapsuleHalfHeight = Capsule->GetScaledCapsuleHalfHeight();

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(Character);

    for (int32 i = 0; i < NumSearchRays; ++i)
    {
        // 360도를 NumSearchRays 만큼 나누어 탐색 방향을 설정합니다.
        const float Angle = (360.0f / NumSearchRays) * i;
        const FVector SearchDirection = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0).GetSafeNormal();

        // 설정된 방향으로 점점 멀리 탐색합니다.
        for (float Distance = SearchIncrement; Distance <= SearchRadius; Distance += SearchIncrement)
        {
            const FVector TestLocation = CurrentLocation + SearchDirection * Distance;

            // 해당 위치에 캐릭터 캡슐이 들어갈 수 있는지 스윕 테스트로 확인합니다.
            FHitResult HitResult;
            const bool bHit = World->SweepSingleByChannel(
                HitResult,
                TestLocation,
                TestLocation,
                FQuat::Identity,
                ECC_Destructible,
                Capsule->GetCollisionShape(),
                QueryParams
            );

            // 충돌이 없었다면, 해당 위치는 안전한 공간입니다.
            if (!bHit)
            {
                FVector FloorCheckStart = TestLocation;
                FVector FloorCheckEnd = FloorCheckStart - FVector(0, 0, 200.f);
                FHitResult FloorHit;

                if (World->LineTraceSingleByChannel(FloorHit, FloorCheckStart, FloorCheckEnd, ECC_WorldStatic, QueryParams))
                {
                    OutLocation = FloorHit.ImpactPoint + FVector(0, 0, 132.f);
                    return true;
                }
            }
        }
    }

    // 모든 방향 탐색에 실패한 경우
    return false;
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
    
    NormalImpulseVector = Hit.ImpactNormal;
    UE_LOG(LogTemp, Warning, TEXT("ImpactNormal - %s"), *NormalImpulseVector.ToString());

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
                HitCount += 3;
                HitLocation = Hit.Location;
                ForceNetUpdate();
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
                    HitCount += 3;
                    HitLocation = Hit.Location;
                    ReserveDestroy();
                    ForceNetUpdate();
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
                OtherActor->SetActorHiddenInGame(true);
                UE_LOG(LogTemp, Warning, TEXT(">>> OnOverlapBegin with %s - StartRestore"), *OtherActor->GetName());
            }
        }
    }
}

void AWTBreakableBlockActor::OnBroken(const FChaosBreakEvent& BreakEvent)
{
    if (HasAuthority())
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Server"), Log_GetFuncName);
    }
    else
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Client"), Log_GetFuncName);
    }

    //if (IsActorInvalid()) return;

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

            UE_LOG(LogWTNetwork, Log, TEXT("%s - %d"), Log_GetFuncName, i);
        }

        if (HasAuthority())
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("%s - Server"), Log_GetFuncName);
        }
        else
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("%s - Client"), Log_GetFuncName);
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
    // GeometryCollectionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    // GeometryCollectionComponent->SetSimulatePhysics(false);
    
    // GeometryCollectionComponent->GetWorld()->GetPhysicsScene()->Flush();

    //if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    //{
    //    for (int32 i = 0; i < Proxy->GetNumTransforms(); ++i)
    //    {
    //        Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));
    //        if (Handle)
    //        {
    //            Handle->SetDisabled(true);
    //        }
    //    }
    //}
    GeometryCollectionComponent->SetCollisionObjectType(CCHANNEL_WTBREAKABLEOVERLAPCHANNEL);

    GeometryCollectionComponent->SetVisibility(false, true);
    SetActorTickEnabled(false);
    Status = EBlockStatus::Finished;
}

void AWTBreakableBlockActor::SpawnNewActor()
{
    if (HasAuthority())
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Server"), Log_GetFuncName);
    }
    else
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Client"), Log_GetFuncName);
    }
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
    if (HasAuthority())
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Server"), Log_GetFuncName);
    }
    else
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Client"), Log_GetFuncName);
    }

    Status = EBlockStatus::Broken;
    
    GeometryCollectionComponent->SetCollisionObjectType(CCHANNEL_WTSKILLAREACHANNEL);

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

            UE_LOG(LogWTNetwork, Log, TEXT("%s - %d"), Log_GetFuncName, i);
        }
    }
}

void AWTBreakableBlockActor::ActiveGeometry()
{
    if (!GeometryCollectionComponent) return;

    GeometryCollectionComponent->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTORGEOMETRY);

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const int32 NumParticles = Proxy->GetNumTransforms();

        for (int32 i = 0; i < NumParticles; ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = static_cast<Chaos::FPBDRigidClusteredParticleHandle*>(Proxy->GetParticle_Internal(i));

            if (!Handle) continue;

            Handle->SetDisabled(false);
            Handle->SetObjectStateLowLevel(Chaos::EObjectStateType::Dynamic);

            UE_LOG(LogWTNetwork, Log, TEXT("%s - %d"), Log_GetFuncName, i);
        }

        if (HasAuthority())
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("%s - Server"), Log_GetFuncName);
        }
        else
        {
            UE_LOG(LogWTNetwork, Warning, TEXT("%s - Client"), Log_GetFuncName);
        }
    }
    OverlapBox->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Overlap);

    GeometryCollectionComponent->MarkRenderStateDirty();
    GeometryCollectionComponent->MarkRenderTransformDirty();
}

void AWTBreakableBlockActor::ChangeMaterial()
{
    if (GetNetMode() == ENetMode::NM_DedicatedServer)
    {
        return;
    }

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

void AWTBreakableBlockActor::CompleteRestore()
{
    // Geometry 비활성화
    DestroyGeometry();

    // 새로운 BA Spawn
    if (HasAuthority())
    {
        SpawnNewActor();
    }

    // Overlap된 포탈이 있다면 파괴
    DestroyPortal();

    if (HasAuthority())
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Server"), Log_GetFuncName);
    }
    else
    {
        UE_LOG(LogWTNetwork, Warning, TEXT("%s - Client"), Log_GetFuncName);
    }

    // 튜토리얼용 Broadcast
    OnTargetActorRestored.Broadcast(this);

    // Actor 파괴
    Destroy();
}

void AWTBreakableBlockActor::CreateOverlapVolume()
{
    FVector BoxExtent = GeometryCollectionComponent->Bounds.BoxExtent;
    float SideLength = BoxExtent.X * 3.0f;

    FVector OffsetVector = NormalImpulseVector.GetSafeNormal() * SideLength;
    FVector SpawnLocation = HitLocation + OffsetVector;
    FRotator SpawnRotation = FRotationMatrix::MakeFromZ(NormalImpulseVector.GetSafeNormal()).Rotator();

    if (!DamageVolume)
    {
        DamageVolume = NewObject<UBoxComponent>(this, TEXT("Damage Volume"));
        DamageVolume->RegisterComponent();
        DamageVolume->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepWorldTransform);
        DamageVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        DamageVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
        DamageVolume->SetCollisionResponseToChannel(CCHANNEL_WTBLUETEAMPAWNCHANNEL, ECR_Overlap);
        DamageVolume->SetCollisionResponseToChannel(CCHANNEL_WTREDTEAMPAWNCHANNEL, ECR_Overlap);
    }

    DamageVolume->SetWorldLocation(SpawnLocation);
    DamageVolume->SetWorldRotation(SpawnRotation);
    DamageVolume->SetBoxExtent(BoxExtent * 2.2);

    GetOverlappingPlayers();

    DrawDebugBox(
        GetWorld(),
        DamageVolume->GetComponentLocation(),        // 중심 좌표
        DamageVolume->GetScaledBoxExtent(),          // Half-Extent
        DamageVolume->GetComponentQuat(),            // 회전
        FColor::Red,                                 // 색상
        true,                                        // 지속 여부 (true면 영구)
        5.0f,                                        // 지속 시간 (초) — false일 경우만 적용
        0,                                           // Depth priority
        2.0f                                         // 선 굵기
    );
}

void AWTBreakableBlockActor::GetOverlappingPlayers()
{
    OverlappingPlayers.Empty();

    if (DamageVolume)
    {
        TArray<AActor*> OverlappingActors;
        DamageVolume->GetOverlappingActors(OverlappingActors);

        for (AActor* OverlappingActor : OverlappingActors)
        {
            AWTCharacterBase* Player = Cast<AWTCharacterBase>(OverlappingActor);
            if (Player)
            {
                OverlappingPlayers.Add(Player);
                UE_LOG(LogTemp, Warning, TEXT("OverlappingPlayers.Add - %s"), *Player->GetName())
            }
        }
    }

    GetWorldTimerManager().SetTimer(DisableTimerHandle, this, &AWTBreakableBlockActor::ApplyDamageToPlayer, 0.3f, false);
}

void AWTBreakableBlockActor::ApplyDamageToPlayer()
{
    for (AWTCharacterBase* Player : OverlappingPlayers)
    {
        // 파괴 중인 조각에 맞았을 때
        if (Status == EBlockStatus::Breaking)
        {
            if (HasAuthority()) // 서버에서만 바인딩 했지만 더블 체크
            {
                UE_LOG(LogWTNetwork, Log, TEXT("Chaos Overlap - Server"));

                if (Player && LastAttacker)
                {
                    uint8 AttackerTeam = LastAttacker->GetPlayerState<AWTPlayerState>()->GetTeam();
                    uint8 MyTeam = Player->GetPlayerState<AWTPlayerState>()->GetTeam();

                    if (!AttackerTeam || !MyTeam) return;

                    if (AttackerTeam != MyTeam)
                    {
                        UE_LOG(LogTemp, Warning, TEXT("Fragment Damage Applied: %s"), *Player->GetName());
                        UGameplayStatics::ApplyDamage(Player, FragmentDamage, LastAttacker, this, UDamageType::StaticClass());
                    }
                }
            }
        }
        // 복원 중인 조각에 맞았을 때
        else if (Status == EBlockStatus::Restoring)
        {
            if (Player && LastAttacker)
            {
                uint8 AttackerTeam = LastAttacker->GetPlayerState<AWTPlayerState>()->GetTeam();
                uint8 MyTeam = Player->GetPlayerState<AWTPlayerState>()->GetTeam();

                if (!AttackerTeam || !MyTeam) return;

                if (AttackerTeam != MyTeam)
                {
                    // 즉사하도록 함
                    UE_LOG(LogTemp, Warning, TEXT("Fragment Damage Applied in Restoring: %s"), *Player->GetName());
                    UGameplayStatics::ApplyDamage(Player, 3000.f, LastAttacker, this, UDamageType::StaticClass());
                }
            }
        }
    }
}

float AWTBreakableBlockActor::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    UE_LOG(LogWTOrderCheck, Warning, TEXT("%s"), Log_GetFuncName);
    
    if (Status == EBlockStatus::Unbroken)
    {
        if (HasAuthority() && DamageEvent.IsOfType(FPointDamageEvent::ClassID))
        {
            UE_LOG(LogWTOrderCheck, Warning, TEXT("%s - UnBroken / HasAuthority()"), Log_GetFuncName);
            const FPointDamageEvent* PointDamage = static_cast<const FPointDamageEvent*>(&DamageEvent);
            HitLocation = PointDamage->HitInfo.ImpactPoint;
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
            HitCount += 1;

            if (HitCount > 2) ReserveDestroy();
            ChangeMaterial();
            ForceNetUpdate();
        }
        // 마지막 공격자 PC 저장
        LastAttacker = EventInstigator;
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
