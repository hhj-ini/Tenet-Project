// WtBreakableBlockActor.cpp

#include "Actor/WtBreakableBlockActor.h"
#include "Kismet/GameplayStatics.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"
#include "PhysicsProxy/GeometryCollectionPhysicsProxy.h"
#include "Field/FieldSystem.h"
#include "Field/FieldSystemObjects.h"

AWTBreakableBlockActor::AWTBreakableBlockActor()
{
    PrimaryActorTick.bCanEverTick = true;

    if (GeometryCollectionComponent)
    {
        GeometryCollectionComponent->SetCollisionProfileName(TEXT("BlockAll"));
        GeometryCollectionComponent->SetNotifyRigidBodyCollision(true);
    }

    static ConstructorHelpers::FObjectFinder<UGeometryCollection> GCAsset(TEXT("/Game/WTIIN/Chaos/GC_BreakableBlock.GC_BreakableBlock"));
    if (GCAsset.Succeeded())
    {
        GeometryAsset = GCAsset.Object;
    }
}

void AWTBreakableBlockActor::BeginPlay()
{
    Super::BeginPlay();

    if (GeometryCollectionComponent)
    {
        GeometryCollectionComponent->SetSimulatePhysics(true);
        GeometryCollectionComponent->EnableClustering = true;
        GeometryCollectionComponent->SetRestCollection(GeometryAsset);
        GeometryCollectionComponent->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnHit);
    }

    BeginTime = GetWorld()->GetTimeSeconds();
}

void AWTBreakableBlockActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsRestoring)
    {
        UpdateRestore(DeltaTime);
    }
}

void AWTBreakableBlockActor::CapturePreBreakStates()
{
    RestoreStateMap.Empty();

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const TArray<Chaos::FPBDRigidClusteredParticleHandle*>& Handles = Proxy->GetParticles();
        for (Chaos::FPBDRigidClusteredParticleHandle* Handle : Handles)
        {
            if (!Handle) continue;

            FFragmentRestoreData State;
            State.ParticleUniqueIdx = Handle->UniqueIdx().Idx; // 고유 ID
            State.TargetPosition = Handle->X();
            State.TargetRotation = Handle->R();

            RestoreStateMap.Add(State.ParticleUniqueIdx, State);
        }
    }
}

void AWTBreakableBlockActor::CapturePostBreakStates()
{
    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const TArray<Chaos::FPBDRigidClusteredParticleHandle*>& Handles = Proxy->GetParticles();
        for (Chaos::FPBDRigidClusteredParticleHandle* Handle : Handles)
        {
            if (!Handle) continue;

            int32 UniqueId = Handle->UniqueIdx().Idx;

            if (FFragmentRestoreData* State = RestoreStateMap.Find(UniqueId))
            {
                State->StartPosition = Handle->X();
                State->StartRotation = Handle->R();
            }
        }
    }
}

void AWTBreakableBlockActor::DestroyActor()
{
    if (!GeometryCollectionComponent || bIsDestroyed) return;

    CapturePreBreakStates();

    URadialFalloff* RadialFalloff = NewObject<URadialFalloff>();
    RadialFalloff->Magnitude = 1000000.f;
    RadialFalloff->Radius = 500.f;
    RadialFalloff->Position = GetActorLocation();
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_ExternalClusterStrain, nullptr, RadialFalloff);

    URadialVector* ExplosionField = NewObject<URadialVector>();
    ExplosionField->Magnitude = 300.f;
    ExplosionField->Position = GetActorLocation();
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_LinearVelocity, nullptr, ExplosionField);

    bIsDestroyed = true;

    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTBreakableBlockActor::StartRestore, 2.f, false);
}

void AWTBreakableBlockActor::StartRestore()
{
    CapturePostBreakStates();

    if (GeometryCollectionComponent)
    {
        GeometryCollectionComponent->SetCollisionProfileName(TEXT("OverlapAll"));
        GeometryCollectionComponent->SetSimulatePhysics(false);
    }

    RestoreElapsedTime = 0.f;
    bIsRestoring = true;
}

void AWTBreakableBlockActor::UpdateRestore(float DeltaTime)
{
    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const TArray<Chaos::FPBDRigidClusteredParticleHandle*>& Handles = Proxy->GetParticles();

        RestoreElapsedTime += DeltaTime;
        float Alpha = FMath::Clamp(RestoreElapsedTime / RestoreDuration, 0.f, 1.f);

        for (Chaos::FPBDRigidClusteredParticleHandle* Handle : Handles)
        {
            if (!Handle) continue;

            int32 UniqueId = Handle->UniqueIdx().Idx;

            if (const FFragmentRestoreData* State = RestoreStateMap.Find(UniqueId))
            {
                FVector NewPosition = FMath::Lerp(State->StartPosition, State->TargetPosition, Alpha);
                FQuat NewRotation = FQuat::Slerp(State->StartRotation, State->TargetRotation, Alpha);

                Handle->X() = NewPosition;
                Handle->R() = NewRotation;

                Chaos::TRigidTransform<Chaos::FReal, 3> NewTransform(NewPosition, NewRotation);
                Handle->UpdateWorldSpaceState(NewTransform, Chaos::FVec3(0.f));
            }
        }
    }

    if (RestoreElapsedTime >= RestoreDuration)
    {
        bIsRestoring = false;
        bIsDestroyed = false;

        if (GeometryCollectionComponent)
        {
            GeometryCollectionComponent->SetCollisionProfileName(TEXT("BlockAll"));
            GeometryCollectionComponent->SetSimulatePhysics(true);
        }
    }
}

void AWTBreakableBlockActor::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    float CurrentTime = GetWorld()->GetTimeSeconds();
    if (OtherActor == this || OtherComp->ComponentHasTag("Floor") || OtherActor->ActorHasTag("Floor") || CurrentTime - BeginTime < 0.5f || bIsDestroyed)
    {
        return;
    }

    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTBreakableBlockActor::DestroyActor, 0.05f, false);
}
