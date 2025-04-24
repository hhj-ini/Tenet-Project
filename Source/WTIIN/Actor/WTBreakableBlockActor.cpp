#include "Actor/WTBreakableBlockActor.h"
#include "Physics/WTCollision.h"

#include "Kismet/GameplayStatics.h"

#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"

#include "Chaos/ChaosSolver.h"
#include "Chaos/ChaosSolverActor.h"

#include "Field/FieldSystem.h"
#include "Field/FieldSystemObjects.h"
#include "Field/FieldSystemComponent.h"

#include "PhysicsProxy/GeometryCollectionPhysicsProxy.h"
#include "PhysicsProxy/FieldSystemProxyHelper.h"


AWTBreakableBlockActor::AWTBreakableBlockActor()
{
	PrimaryActorTick.bCanEverTick = true;

	GCComponent = GetGeometryCollectionComponent();
	
	if (GCComponent)
	{
		// 충돌 프로필 설정
		GCComponent->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOR);

		// OnComponentHit 이벤트 수신 활성화
		GCComponent->SetNotifyRigidBodyCollision(true);
	}

	// Geometry Collection load
	static ConstructorHelpers::FObjectFinder<UGeometryCollection> GCAsset(TEXT("/Game/WTIIN/Chaos/GC_BreakableBlock.GC_BreakableBlock"));
	if (GCAsset.Succeeded())
	{
		GeometryAsset = GCAsset.Object;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GCAsset not found"));
	}
}

void AWTBreakableBlockActor::DestroyActor()
{
	UE_LOG(LogTemp, Warning, TEXT("Called AWTBreakableBlockActor::DestroyActor()"));

	if (!GCComponent || bIsDestroyed) return;

	// Field 생성 (Block 깨짐)
	URadialFalloff* RadialFalloff = NewObject<URadialFalloff>();
	RadialFalloff->Magnitude = 500000.0f; // 강도 조정
	RadialFalloff->MinRange = 0.0f;
	RadialFalloff->MaxRange = 500.0f;
	RadialFalloff->Default = 0.0f;
	RadialFalloff->Radius = 500.f;
	RadialFalloff->Position = GetActorLocation(); // 파괴 중심

	// 적용
	GCComponent->ApplyPhysicsField(
		true, // Enabled
		EGeometryCollectionPhysicsTypeEnum::Chaos_ExternalClusterStrain, // 정확한 Target
		nullptr, // MetaData
		RadialFalloff // FieldNode
	);

	// Field 생성 (Block 날림)
	URadialVector* ExplosionField = NewObject<URadialVector>();
	ExplosionField->Magnitude = 300.0f;               // 초기 속도 세기
	ExplosionField->Position = GetActorLocation();   // 폭발 중심

	// 적용
	GCComponent->ApplyPhysicsField(
		true,
		EGeometryCollectionPhysicsTypeEnum::Chaos_LinearVelocity,
		nullptr,
		ExplosionField
	);

	CaptureInitialFragmentStates();
	bIsDestroyed = true;

	// GCComponent->MarkRenderStateDirty();
}

void AWTBreakableBlockActor::RestoreActor()
{
	if (!GCComponent || !bIsDestroyed || InitialStates.Num() == 0) return;

	if (FGeometryCollectionPhysicsProxy* Proxy = GCComponent->GetPhysicsProxy())
	{
		TArray<Chaos::FPBDRigidClusteredParticleHandle*> Handles = Proxy->GetParticles();

		for (int32 i = 0; i < Handles.Num(); ++i)
		{
			if (!Handles[i] || !InitialStates.IsValidIndex(i)) continue;

			if (Handles[i]->ObjectState() == Chaos::EObjectStateType::Dynamic)
			{
				Handles[i]->SetObjectStateLowLevel(Chaos::EObjectStateType::Kinematic);
				Handles[i]->V() = FVector::ZeroVector;
				Handles[i]->W() = FVector::ZeroVector;
			}
		}
	}
	
	bIsRestoring = true;
	RestoreElapsedTime = 0.f;
}

void AWTBreakableBlockActor::BeginPlay()
{
	Super::BeginPlay();

	// 충돌 및 물리 설정
	if (GCComponent)
	{
		GCComponent->SetNotifyRigidBodyCollision(true);
		GCComponent->SetSimulatePhysics(true);
		GCComponent->EnableClustering = true;
		GCComponent->SetRestCollection(GeometryAsset);
		GCComponent->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOR);
		GCComponent->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnHit);
	}

	BeginTime = GetWorld()->GetTimeSeconds();
}

void AWTBreakableBlockActor::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	float CurrentTime = GetWorld()->GetTimeSeconds();
	// 자신이나 바닥과의 충돌 무시, 플레이 시작 이후 0.5초간 무시, 파괴된 상태라면 무시
	if (OtherActor == this ||
		OtherComp->ComponentHasTag("Floor") || OtherActor->ActorHasTag("Floor") ||
		CurrentTime - BeginTime < 0.5f || bIsDestroyed) return;

	UE_LOG(LogTemp, Warning, TEXT("AWTBreakableBlockActor::OnHit Called with %s"), *OtherActor->GetName());

	// 0.05초 딜레이 후에 파괴 적용
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTBreakableBlockActor::DestroyActor, 0.05f, false);
}

void AWTBreakableBlockActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsRestoring)
	{
		UpdateRestore(DeltaTime);
	}
}

void AWTBreakableBlockActor::CaptureInitialFragmentStates()
{
	InitialStates.Empty();

	if (FGeometryCollectionPhysicsProxy* Proxy = GCComponent->GetPhysicsProxy())
	{
		const TArray<Chaos::FPBDRigidClusteredParticleHandle*> Handles = Proxy->GetParticles();

		for (int32 i = 0; i < Handles.Num(); ++i)
		{
			if (!Handles[i]) continue;

			FFragmentInitialState State;
			State.Position = Handles[i]->X();
			State.Rotation = Handles[i]->R();
			State.LinearVelocity = Handles[i]->V();
			State.AngularVelocity = Handles[i]->W();
			InitialStates.Add(State);
		}
	}
}

void AWTBreakableBlockActor::UpdateRestore(float DeltaTime)
{
	if (FGeometryCollectionPhysicsProxy* Proxy = GCComponent->GetPhysicsProxy())
	{
		TArray<Chaos::FPBDRigidClusteredParticleHandle*> Handles = Proxy->GetParticles();

		RestoreElapsedTime += DeltaTime;
		float Alpha = FMath::Clamp(RestoreElapsedTime / RestoreDuration, 0.f, 1.f);

		for (int32 i = 0; i < Handles.Num(); ++i)
		{
			if (!Handles[i] || !InitialStates.IsValidIndex(i)) continue;

			const FFragmentInitialState& Init = InitialStates[i];
			FVector NewPosition = FMath::Lerp(Handles[i]->X(), Init.Position, Alpha);
			FQuat NewRotation = FQuat::Slerp(Handles[i]->R(), Init.Rotation, Alpha);

			Handles[i]->X() = NewPosition;
			Handles[i]->R() = NewRotation;
		}
	}

	if (RestoreElapsedTime >= 2.f)
	{
		bIsRestoring = false;
		bIsDestroyed = false;
	}
}
