#include "Actor/WTBreakableBlockActor.h"
#include "Kismet/GameplayStatics.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"
#include "PhysicsProxy/GeometryCollectionPhysicsProxy.h"
#include "Field/FieldSystem.h"
#include "Field/FieldSystemObjects.h"
#include "Physics/WTCollision.h"
#include "GameFramework/Character.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Interface/WTRestoreBlockInterface.h"

TSet<TWeakObjectPtr<AWTBreakableBlockActor>> AWTBreakableBlockActor::InvalidActors;

AWTBreakableBlockActor::AWTBreakableBlockActor()
{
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

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MatAsset(TEXT("/Game/WTIIN/Model/BreakableBlock/M_BreakableBlock_translucent.M_BreakableBlock_translucent"));
    if (MatAsset.Succeeded())
    {
        TranslucentMaterial = MatAsset.Object;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Material Asset not found"));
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
        GeometryCollectionComponent->SetSimulatePhysics(true);
        GeometryCollectionComponent->EnableClustering = true;
        GeometryCollectionComponent->SetNotifyRigidBodyCollision(true);

        // 충돌 프로필 설정
        GeometryCollectionComponent->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOR);
        GeometryCollectionComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        GeometryCollectionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
        GeometryCollectionComponent->SetCollisionObjectType(ECC_WorldDynamic);

        // 이벤트 바인드
        GeometryCollectionComponent->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnHit);
        GeometryCollectionComponent->OnChaosBreakEvent.AddDynamic(this, &AWTBreakableBlockActor::OnBroken);
        GeometryCollectionComponent->OnComponentBeginOverlap.AddDynamic(this, &AWTBreakableBlockActor::OnOverlapBegin);
        GeometryCollectionComponent->SetGenerateOverlapEvents(true);
    }

    BeginTime = GetWorld()->GetTimeSeconds();
}

void AWTBreakableBlockActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (Status == EBlockStatus::Restoring)
    {
        UpdateRestore(DeltaTime);
    }
}

void AWTBreakableBlockActor::CapturePreBreakStates()
{
    InitialStates.Empty();

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const TArray<Chaos::FPBDRigidClusteredParticleHandle*>& Handles = Proxy->GetParticles();
        for (Chaos::FPBDRigidClusteredParticleHandle* Handle : Handles)
        {
            if (!Handle) continue;
            Handle->SetDisabled(false);

            FFragmentRestoreData State;
            State.TargetPosition = Handle->X();
            State.TargetRotation = Handle->R();
            InitialStates.Add(State);
        }
    }
}

void AWTBreakableBlockActor::CapturePostBreakStates()
{
    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const TArray<Chaos::FPBDRigidClusteredParticleHandle*>& Handles = Proxy->GetParticles();
        for (int32 i = 0; i < Handles.Num(); ++i)
        {
            if (!Handles.IsValidIndex(i) || !InitialStates.IsValidIndex(i)) continue;
            if (!Handles[i]) continue;

            InitialStates[i].StartPosition = Handles[i]->X();
            InitialStates[i].StartRotation = Handles[i]->R();

            UE_LOG(LogTemp, Warning, TEXT("[CapturePost] Index %d: Disabled = %d, Mass = %.2f, InCluster = %s"),
                i,
                Handles[i]->Disabled() ? 1 : 0,
                Handles[i]->M(),
                Handles[i]->InternalCluster() ? TEXT("True") : TEXT("False"));
        }
    }
}

void AWTBreakableBlockActor::DestroyActor()
{
    if (!GeometryCollectionComponent || Status != EBlockStatus::PendingBreak) return;

    UE_LOG(LogTemp, Warning, TEXT("DestroyActor"));

    HitLocation.Z -= 80.f;

    // 부수는 Field
    URadialFalloff* RadialFalloff = NewObject<URadialFalloff>();
    RadialFalloff->Magnitude = 5000000.f;
    RadialFalloff->Radius = 500.f;
    RadialFalloff->Position = GetActorLocation();
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_ExternalClusterStrain, nullptr, RadialFalloff);

    // 날리는 Field
    URadialVector* ExplosionField = NewObject<URadialVector>();
    ExplosionField->Magnitude = 250.f;
    ExplosionField->Position = HitLocation;
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_LinearVelocity, nullptr, ExplosionField);

    CapturePreBreakStates();

    // GetWorldTimerManager().SetTimer(RestoreTimerHandle, this, &AWTBreakableBlockActor::StartRestore, 2.f, false);

    // GetWorldTimerManager().SetTimer(DisableTimerHandle, this, &AWTBreakableBlockActor::ChangeMaterialTranslucent, 5.f, false);
}


void AWTBreakableBlockActor::StartRestore()
{
    if (Status != EBlockStatus::Broken) return;

    PrepareRestoreHandles();

    Status = EBlockStatus::Restoring;
    CapturePostBreakStates();

    HandleCollisionStatus();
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
        const auto& Handles = Proxy->GetParticles();

        for (int32 i = 0; i < Handles.Num(); ++i)
        {
            if (!Handles.IsValidIndex(i) || !InitialStates.IsValidIndex(i)) continue;

            Chaos::FPBDRigidClusteredParticleHandle* Handle = Handles[i];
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
        Status = EBlockStatus::Finished;

        if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
        {
            const auto& Handles = Proxy->GetParticles();
            for (auto* Handle : Handles)
            {
                if (Handle)
                {
                    Handle->SetDisabled(true);
                }
            }
        }
        GeometryCollectionComponent->SetVisibility(false, true);
        GeometryCollectionComponent->SetSimulatePhysics(false);

        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AWTBreakableBlockActor* NewBlock = GetWorld()->SpawnActor<AWTBreakableBlockActor>(GetClass(), GetActorTransform(), SpawnParams);

        UE_LOG(LogTemp, Warning, TEXT("Restore Complete"));
        Destroy();
    }

    // 렌더링, 충돌 영역 갱신 (필수)
    GeometryCollectionComponent->MarkRenderTransformDirty();
    GeometryCollectionComponent->MarkRenderDynamicDataDirty();
}

void AWTBreakableBlockActor::ChangeMaterialTranslucent()
{
    GeometryCollectionComponent->SetMaterial(0, TranslucentMaterial);
}

void AWTBreakableBlockActor::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    const float CurrentTime = GetWorld()->GetTimeSeconds();

    if (OtherComp->GetCollisionObjectType() == ECC_WorldStatic) return;
    if (IsActorInvalid())
    {
        // UE_LOG(LogTemp, Warning, TEXT("OnHit Rejected - IsActorInvalid"));
        return;
    }
    if (OtherActor == this || !OtherActor) return;
    if (CurrentTime - BeginTime < 0.5f) return;
    if (OtherActor->IsA(ACharacter::StaticClass())) return;
    if (OtherActor->IsA(AWTBreakableBlockActor::StaticClass())) return;

    if (Status == EBlockStatus::Unbroken)
    {
        if (OtherActor->IsA(AWTBreakableBlockActor::StaticClass())) return;
        HitCount += 1;
        const FString ValidText = AWTBreakableBlockActor::IsActorInvalid() ? TEXT("True") : TEXT("False");
        UE_LOG(LogTemp, Warning, TEXT("[OnHit] This: %s | IsInvalid: %s"), *GetName(), *ValidText);

        if (HitCount > 2)
        {
            Status = EBlockStatus::PendingBreak;
            HitLocation = Hit.ImpactPoint;

            GetWorldTimerManager().SetTimer(DestroyTimerHandle, this, &AWTBreakableBlockActor::DestroyActor, 0.05f, false);
        }
    }
    else if (Status == EBlockStatus::Broken)
    {
        UE_LOG(LogTemp, Warning, TEXT("[OnHit] Status Broken"));
        if (IWTRestoreBlockInterface* Other = Cast<IWTRestoreBlockInterface>(OtherActor))
        {
            if (Other && Other->IsRicoProjectile())
            {
                StartRestore();
                UE_LOG(LogTemp, Warning, TEXT("[OnHit] StartRestore"));
            }
        }
    }
}

void AWTBreakableBlockActor::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (Status == EBlockStatus::Broken || Status == EBlockStatus::Restoring)
    {
        if (!OtherActor || !OtherComp) return;

        if (OtherActor->IsA(ACharacter::StaticClass()))
        {
            if (UWTCharacterStatComponent* StatComp = OtherActor->FindComponentByClass<UWTCharacterStatComponent>())
            {
                UE_LOG(LogTemp, Warning, TEXT("Fragment Damage Applied: %s"), *OtherActor->GetName());
                StatComp->ApplyDamage(FragmentDamage);
            }
        }
    }
}

void AWTBreakableBlockActor::OnBroken(const FChaosBreakEvent& BreakEvent)
{
    if (Status != EBlockStatus::PendingBreak) return;

    UE_LOG(LogTemp, Warning, TEXT(">>> OnBroken fired. Breaking has occurred."));

    CapturePreBreakStates();
    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const auto& Handles = Proxy->GetParticles();
        UE_LOG(LogTemp, Warning, TEXT("[검증] 파편 개수: %d"), Handles.Num());
        UE_LOG(LogTemp, Warning, TEXT("[검증] 캡처된 상태 개수: %d"), InitialStates.Num());
    }
    GeometryCollectionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    //GetWorld()->GetTimerManager().SetTimer(
    //    DisableTimerHandle, // FTimerHandle 멤버
    //    FTimerDelegate::CreateUObject(this, &AWTBreakableBlockActor::HandleCollisionStatus),
    //    2.0f,
    //    false // 반복 아님
    //);
    Status = EBlockStatus::Broken;
}

void AWTBreakableBlockActor::PrepareRestoreHandles()
{
    if (!GeometryCollectionComponent) return;

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const TArray<Chaos::FPBDRigidClusteredParticleHandle*>& Handles = Proxy->GetParticles();

        const float InterpDuration = 2.f; // 보간 시간 (RestoreTimer와 일치시킬 것)

        for (int32 i = 0; i < Handles.Num(); ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = Handles[i];
            if (!Handle || !InitialStates.IsValidIndex(i)) continue;

            // 1. 비활성화 해제
            Handle->SetDisabled(false);

            // 2. 질량 보정 (optional, 너무 작거나 큰 값은 정지 원인 가능성 있음)
            float ClampedMass = FMath::Clamp(Handle->M(), 1.f, 300.f);
            Handle->SetM(ClampedMass);

            // 3. 속도 보간 적용
            const FVector Start = Handle->X();
            const FVector Target = InitialStates[i].TargetPosition;

            const FVector Velocity = (Target - Start) / InterpDuration;
            Handle->SetV(Velocity);

            const FQuat StartRot = Handle->R();
            const FQuat TargetRot = InitialStates[i].TargetRotation;
            const FQuat DeltaRot = TargetRot * StartRot.Inverse();
            FVector Axis;
            float Angle;
            DeltaRot.ToAxisAndAngle(Axis, Angle);
            FVector AngularVelocity = Axis * (Angle / InterpDuration);

            Handle->SetW(AngularVelocity);  // 각속도 설정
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

void AWTBreakableBlockActor::RequestRestore()
{
    StartRestore();
}

void AWTBreakableBlockActor::HandleCollisionStatus()
{
    if (!GeometryCollectionComponent) return;

    if (Status == EBlockStatus::Broken)
    {
        // GeometryCollectionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
        // GeometryCollectionComponent->SetSimulatePhysics(false);

        if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
        {
            for (Chaos::FPBDRigidClusteredParticleHandle* Handle : Proxy->GetParticles())
            {
                if (Handle)
                {
                    Handle->SetDisabled(true);
                    Handle->SetObjectStateLowLevel(Chaos::EObjectStateType::Static);
                }
            }
        }
        
        // 렌더, 충돌 정보 동기화
        GeometryCollectionComponent->MarkRenderStateDirty();
        GeometryCollectionComponent->MarkRenderTransformDirty();
    }
    else if (Status == EBlockStatus::Restoring)
    {
        // Sweep 및 충돌 가능하도록 복구
        GeometryCollectionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
        GeometryCollectionComponent->SetCollisionResponseToAllChannels(ECR_Block); // 필요한 채널만 선택도 가능
        GeometryCollectionComponent->SetSimulatePhysics(true);

        if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
        {
            for (Chaos::FPBDRigidClusteredParticleHandle* Handle : Proxy->GetParticles())
            {
                if (Handle)
                {
                    Handle->SetDisabled(false);
                    Handle->SetObjectStateLowLevel(Chaos::EObjectStateType::Dynamic);
                }
            }
        }
    }
}
