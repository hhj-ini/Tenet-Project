#include "Actor/WTBreakableBlockActor.h"
#include "Kismet/GameplayStatics.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"
#include "PhysicsProxy/GeometryCollectionPhysicsProxy.h"
#include "Field/FieldSystem.h"
#include "Field/FieldSystemObjects.h"
#include "Physics/WTCollision.h"

AWTBreakableBlockActor* BreakOwner = nullptr; // 전역 제어용 포인터

AWTBreakableBlockActor::AWTBreakableBlockActor()
{
    PrimaryActorTick.bCanEverTick = true;

    if (GeometryCollectionComponent)
    {
        GeometryCollectionComponent->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOR);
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
        UE_LOG(LogTemp, Warning, TEXT("Block Geometry Collection Asset not found"));
    }
}

void AWTBreakableBlockActor::BeginPlay()
{
    Super::BeginPlay();

    if (GeometryCollectionComponent)
    {
        GeometryCollectionComponent->SetSimulatePhysics(true);
        GeometryCollectionComponent->SetRestCollection(GeometryAsset);
        GeometryCollectionComponent->SetNotifyBreaks(true);
        GeometryCollectionComponent->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnHit);
        GeometryCollectionComponent->OnChaosBreakEvent.AddDynamic(this, &AWTBreakableBlockActor::OnBroken);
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
    if (!GeometryCollectionComponent || Status != EBlockStatus::PendingBreak) return;

    UE_LOG(LogTemp, Warning, TEXT("DestroyActor"));

    HitLocation.Z -= 80.f;

    URadialFalloff* RadialFalloff = NewObject<URadialFalloff>();
    RadialFalloff->Magnitude = 1000000.f;
    RadialFalloff->Radius = 500.f;
    RadialFalloff->Position = HitLocation;
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_ExternalClusterStrain, nullptr, RadialFalloff);

    URadialVector* ExplosionField = NewObject<URadialVector>();
    ExplosionField->Magnitude = 500.f;
    ExplosionField->Position = HitLocation;
    GeometryCollectionComponent->ApplyPhysicsField(true, EGeometryCollectionPhysicsTypeEnum::Chaos_LinearVelocity, nullptr, ExplosionField);

    GetWorldTimerManager().SetTimer(RestoreTimerHandle, this, &AWTBreakableBlockActor::StartRestore, 2.f, false);
}


void AWTBreakableBlockActor::StartRestore()
{
    if (Status != EBlockStatus::Broken) return;

    Status = EBlockStatus::Restoring;
    CapturePostBreakStates();

    if (GeometryCollectionComponent)
    {
        GeometryCollectionComponent->SetCollisionProfileName(TEXT("OverlapAll"));
        GeometryCollectionComponent->SetSimulatePhysics(true);

        if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
        {
            for (Chaos::FPBDRigidClusteredParticleHandle* Handle : Proxy->GetParticles())
            {
                if (Handle) Handle->SetDisabled(false);
            }
        }
    }

    RestoreElapsedTime = 0.f;
}

void AWTBreakableBlockActor::UpdateRestore(float DeltaTime)
{
    if (Status != EBlockStatus::Restoring) return;

    RestoreElapsedTime += DeltaTime;
    float Alpha = FMath::Clamp(RestoreElapsedTime / RestoreDuration, 0.f, 1.f);

    if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
    {
        const auto& Handles = Proxy->GetParticles();
        for (int32 i = 0; i < Handles.Num(); ++i)
        {
            if (!Handles.IsValidIndex(i) || !InitialStates.IsValidIndex(i)) continue;

            const void* Key = static_cast<void*>(Handles[i]);
            UE_LOG(LogTemp, Warning, TEXT("[Restore] Handle[%d] 주소: %p"), i, Key);

            const auto& State = InitialStates[i];
            FVector NewPos = FMath::Lerp(State.StartPosition, State.TargetPosition, Alpha);
            FQuat NewRot = FQuat::Slerp(State.StartRotation, State.TargetRotation, Alpha);

            Handles[i]->X() = NewPos;
            Handles[i]->R() = NewRot;

            Chaos::TRigidTransform<Chaos::FReal, 3> NewTransform(NewPos, NewRot);
            Handles[i]->UpdateWorldSpaceState(NewTransform, Chaos::FVec3(0.f));

            /*UE_LOG(LogTemp, Log, TEXT("Fragment %d: Position = %s, Rotation = %s"),
                i, *NewPos.ToString(), *NewRot.ToString());*/
        }
    }

    if (RestoreElapsedTime >= RestoreDuration)
    {
        Status = EBlockStatus::Finished;
        UE_LOG(LogTemp, Warning, TEXT("[Restore] BreakOwner cleared."));
        BreakOwner = nullptr;

        if (FGeometryCollectionPhysicsProxy* Proxy = GeometryCollectionComponent->GetPhysicsProxy())
        {
            const auto& Handles = Proxy->GetParticles();
            for (auto* Handle : Handles)
            {
                if (Handle)
                {
                    Handle->SetDisabled(true); // 비활성화
                }
            }
        }
        GeometryCollectionComponent->SetVisibility(false, true);
        GeometryCollectionComponent->SetSimulatePhysics(false);

        FActorSpawnParameters SpawnParams;
        SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        GetWorld()->SpawnActor<AWTBreakableBlockActor>(GetClass(), GetActorTransform(), SpawnParams);

        UE_LOG(LogTemp, Warning, TEXT("Restore Complete"));
        Destroy();
    }
}


void AWTBreakableBlockActor::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    const float CurrentTime = GetWorld()->GetTimeSeconds();

    if (OtherActor == this || !OtherActor ||
        OtherComp->ComponentHasTag("Floor") || OtherActor->ActorHasTag("Floor") ||
        CurrentTime - BeginTime < 0.5f || Status != EBlockStatus::Unbroken)
    {
        return;
    }

    if (BreakOwner != nullptr && BreakOwner != this)
    {
        UE_LOG(LogTemp, Warning, TEXT("Another instance already started breaking process."));
        return;
    }

    BreakOwner = this;
    UE_LOG(LogTemp, Warning, TEXT("[OnHit] Registering self as BreakOwner"));

    Status = EBlockStatus::PendingBreak;
    HitLocation = Hit.ImpactPoint;
    GetWorldTimerManager().SetTimer(DestroyTimerHandle, this, &AWTBreakableBlockActor::DestroyActor, 0.05f, false);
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

    Status = EBlockStatus::Broken;
}


