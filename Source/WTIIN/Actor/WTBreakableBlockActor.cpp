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

    GeometryCollectionComponent = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("GeometryCollectionComponent"));
    RootComponent = GeometryCollectionComponent;

    if (GeometryCollectionComponent)
    {
        GeometryCollectionComponent->SetCollisionProfileName(TEXT("BlockAll"));
        GeometryCollectionComponent->SetNotifyRigidBodyCollision(true);
        GeometryCollectionComponent->EnableClustering = false;
    }

    static ConstructorHelpers::FObjectFinder<UGeometryCollection> GCAsset(TEXT("/Game/WTIIN/Chaos/GC_Block.GC_Block"));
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
    InitialStates.Empty();

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const auto& Handles = Proxy->GetParticles();
        for (int32 i = 0; i < Handles.Num(); ++i)
        {
            Chaos::FPBDRigidClusteredParticleHandle* Handle = Handles[i];
            if (!Handle) continue;

            FFragmentRestoreData State;
            State.Index = i;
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
        const auto& Handles = Proxy->GetParticles();
        for (FFragmentRestoreData& State : InitialStates)
        {
            if (!Handles.IsValidIndex(State.Index)) continue;
            Chaos::FPBDRigidClusteredParticleHandle* Handle = Handles[State.Index];
            if (!Handle) continue;

            State.StartPosition = Handle->X();
            State.StartRotation = Handle->R();
        }
    }
}

void AWTBreakableBlockActor::DestroyActor()
{
    if (!GeometryCollectionComponent || bIsDestroyed) return;

    CapturePreBreakStates();

    HitLocation.Z -= 70.f;

    URadialFalloff* RadialFalloff = NewObject<URadialFalloff>();
    RadialFalloff->Magnitude = 1000000.f;
    RadialFalloff->Radius = 500.f;
    RadialFalloff->Position = HitLocation;
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_ExternalClusterStrain, nullptr, RadialFalloff);

    URadialVector* ExplosionField = NewObject<URadialVector>();
    ExplosionField->Magnitude = 500.f;
    ExplosionField->Position = HitLocation;
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_LinearVelocity, nullptr, ExplosionField);

    bIsDestroyed = true;

    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTBreakableBlockActor::StartRestore, 2.f, false);
}

void AWTBreakableBlockActor::StartRestore()
{
    CapturePostBreakStates();

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const auto& Handles = Proxy->GetParticles();
        for (const FFragmentRestoreData& State : InitialStates)
        {
            if (!Handles.IsValidIndex(State.Index)) continue;
            Chaos::FPBDRigidClusteredParticleHandle* Handle = Handles[State.Index];
            if (!Handle) continue;

            // Handle->SetObjectStateLowLevel(Chaos::EObjectStateType::Kinematic);
            Handle->SetDisabledLowLevel(true);
        }
    }

    GeometryCollectionComponent->SetCollisionProfileName(TEXT("OverlapAll"));
    GeometryCollectionComponent->SetSimulatePhysics(false);

    RestoreElapsedTime = 0.f;
    bIsRestoring = true;
}

void AWTBreakableBlockActor::UpdateRestore(float DeltaTime)
{
    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const auto& Handles = Proxy->GetParticles();

        if (InitialStates.Num() != Handles.Num())
        {
            UE_LOG(LogTemp, Warning, TEXT("[Restore] Mismatch: InitialStates=%d, Handles=%d"), InitialStates.Num(), Handles.Num());
        }

        RestoreElapsedTime += DeltaTime;
        float Alpha = FMath::Clamp(RestoreElapsedTime / RestoreDuration, 0.f, 1.f);

        for (const FFragmentRestoreData& State : InitialStates)
        {
            if (!Handles.IsValidIndex(State.Index))
            {
                UE_LOG(LogTemp, Warning, TEXT("[Restore] Invalid Handle Index: %d (Handles.Num() = %d)"), State.Index, Handles.Num());
                continue;
            }

            Chaos::FPBDRigidClusteredParticleHandle* Handle = Handles[State.Index];
            if (!Handle)
            {
                UE_LOG(LogTemp, Warning, TEXT("[Restore] Null Handle at Index: %d"), State.Index);
                continue;
            }

            // Solver 완전 제거 (복원 목적)
            Handle->SetDisabledLowLevel(true);

            FVector PrevPosition = Handle->X();
            FQuat PrevRotation = Handle->R();

            FVector NewPosition = FMath::Lerp(State.StartPosition, State.TargetPosition, Alpha);
            FQuat NewRotation = FQuat::Slerp(State.StartRotation, State.TargetRotation, Alpha);

            Handle->X() = NewPosition;
            Handle->R() = NewRotation;

            Chaos::TRigidTransform<Chaos::FReal, 3> NewTransform(NewPosition, NewRotation);
            Handle->UpdateWorldSpaceState(NewTransform, Chaos::FVec3(0.f));
            GeometryCollectionComponent->MarkRenderStateDirty();

            UE_LOG(LogTemp, Warning, TEXT("[Restore] [%d] Pos: %.2f -> %.2f | Rot: %.2f -> %.2f | Alpha: %.2f"),
                State.Index,
                PrevPosition.Size(), NewPosition.Size(),
                PrevRotation.Size(), NewRotation.Size(),
                Alpha);
        }
    }

    if (RestoreElapsedTime >= RestoreDuration)
    {
        bIsRestoring = false;
        bIsDestroyed = false;

        GeometryCollectionComponent->SetCollisionProfileName(TEXT("BlockAll"));
        GeometryCollectionComponent->SetSimulatePhysics(true);
    }
}

void AWTBreakableBlockActor::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    float CurrentTime = GetWorld()->GetTimeSeconds();
    if (OtherActor == this || OtherComp->ComponentHasTag("Floor") || OtherActor->ActorHasTag("Floor") || CurrentTime - BeginTime < 0.5f || bIsDestroyed)
    {
        return;
    }

    HitLocation = Hit.ImpactPoint;
    HitNormal = Hit.ImpactNormal;

    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTBreakableBlockActor::DestroyActor, 0.05f, false);
}
