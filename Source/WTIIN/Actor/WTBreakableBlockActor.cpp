#include "Actor/WTBreakableBlockActor.h"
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
        GeometryCollectionComponent->EnableClustering = true;
    }

    static ConstructorHelpers::FObjectFinder<UGeometryCollection> GCAsset(TEXT("/Game/WTIIN/Chaos/GC_WTBlock.GC_WTBlock"));
    if (GCAsset.Succeeded())
    {
        GeometryAsset = GCAsset.Object;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Asset not found"));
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
    InitialStates.Empty();

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const TArray<Chaos::FPBDRigidClusteredParticleHandle*>& Handles = Proxy->GetParticles();
        for (Chaos::FPBDRigidClusteredParticleHandle* Handle : Handles)
        {
            if (!Handle) continue;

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

    GeometryCollectionComponent->SetCollisionProfileName(TEXT("OverlapAll"));
    GeometryCollectionComponent->SetSimulatePhysics(false);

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

        for (int32 i = 0; i < Handles.Num(); ++i)
        {
            if (!Handles.IsValidIndex(i) || !InitialStates.IsValidIndex(i)) continue;
            if (!Handles[i])
            {
                UE_LOG(LogTemp, Error, TEXT("[Restore] [%d] Handle is nullptr"), i);
                continue;
            }
            else if (Handles[i]->Disabled())
            {
                UE_LOG(LogTemp, Warning, TEXT("[Restore] [%d] Handle is DISABLED"), i);
            }
            else
            {
                UE_LOG(LogTemp, Warning, TEXT("[Restore] [%d] Handle is Active"), i);
            }



            const FFragmentRestoreData& State = InitialStates[i];

            FVector NewPosition = FMath::Lerp(State.StartPosition, State.TargetPosition, Alpha);
            FQuat NewRotation = FQuat::Slerp(State.StartRotation, State.TargetRotation, Alpha);

            Handles[i]->X() = NewPosition;
            Handles[i]->R() = NewRotation;

            Chaos::TRigidTransform<Chaos::FReal, 3> NewTransform(NewPosition, NewRotation);
            Handles[i]->UpdateWorldSpaceState(NewTransform, Chaos::FVec3(0.f));
        }
    }

    if (RestoreElapsedTime >= RestoreDuration)
    {
        bIsRestoring = false;
        bIsDestroyed = false;

        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AWTBreakableBlockActor* NewActor = GetWorld()->SpawnActor<AWTBreakableBlockActor>(GetClass(), GetActorTransform(), SpawnParams);
        Destroy();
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

    FTimerHandle TimerHandle;
    GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTBreakableBlockActor::DestroyActor, 0.05f, false);
}
