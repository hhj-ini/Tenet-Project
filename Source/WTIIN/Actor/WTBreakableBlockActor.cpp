// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBreakableBlockActor.h"
#include "Physics/WTCollision.h"

#include "Kismet/GameplayStatics.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"
#include "PhysicsProxy/GeometryCollectionPhysicsProxy.h"

#include "Chaos/CacheManagerActor.h"
#include "Chaos/CacheCollection.h"
#include "Chaos/ChaosCache.h"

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
	static ConstructorHelpers::FObjectFinder<UGeometryCollection> GCAsset(TEXT("/Game/WTIIN/Blueprint/GC_BreakableBlock.GC_BreakableBlock"));
	if (GCAsset.Succeeded() && GCComponent)
	{
		GeometryAsset = GCAsset.Object;
	}
}

void AWTBreakableBlockActor::DestroyActor()
{
	UE_LOG(LogTemp, Warning, TEXT("Called AWTBreakableBlockActor::DestroyActor()"));

	bIsDestroyed = true;

	// 물리 시뮬레이션 비활성화
	GCComponent->SetSimulatePhysics(false);
	GCComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Cache 재생
	if (CacheManager)
	{
		CacheManager->SetStartTime(0.f);
		CacheManager->CacheMode = ECacheMode::Play;

		CacheManager->TickActor(0.f, LEVELTICK_All, CacheManager->PrimaryActorTick);
	}
}

void AWTBreakableBlockActor::RestoreActor()
{
	bIsRestoring = true;
}

void AWTBreakableBlockActor::BeginPlay()
{
	Super::BeginPlay();

	GetGeometryCollectionComponent()->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnHit);

	// Geometry Collection 적용
	GetGeometryCollectionComponent()->SetRestCollection(GeometryAsset);

	// 물리 시뮬레이션 활성화
	GCComponent->SetSimulatePhysics(true);

	// Cache Manager load
	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AChaosCacheManager::StaticClass(), FoundActors);

	if (FoundActors.Num() > 0)
	{
		AChaosCacheManager* FoundCacheManager = Cast<AChaosCacheManager>(FoundActors[0]);
		if (FoundCacheManager)
		{
			CacheManager = FoundCacheManager;

			// 대상 컴포넌트 등록
			CacheManager->FindOrAddObservedComponent(GCComponent);
			
			CacheManager->CacheMode = ECacheMode::None;

			// Cache 재생 시간 얻기
			MaxCacheTime = CacheManager->CacheCollection->GetMaxDuration();
		}
	}

	BeginTime = GetWorld()->GetTimeSeconds();
}

void AWTBreakableBlockActor::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	float CurrentTime = GetWorld()->GetTimeSeconds();
	// 자신이나 바닥과의 충돌 무시, 플레이 시작 이후 0.5초간 무시, 파괴된 상태라면 무시
	if (OtherActor == this || 
		OtherComp->ComponentHasTag("Floor") || 
		OtherActor->ActorHasTag("Floor") ||
		CurrentTime - BeginTime < 0.5f || 
		bIsDestroyed) return;

	//if (!IsValid(OtherActor))
	//{
	//	UE_LOG(LogTemp, Warning, TEXT("AWTBreakableBlockActor::OnHit - Other Actor is invalid!"));
	//	return;
	//}

	UE_LOG(LogTemp, Warning, TEXT("AWTBreakableBlockActor::OnHit Called with %s"), *OtherActor->GetName());

	HitNumber++;
	if (HitNumber == 2)
	{
		HitNumber = 0;
		DestroyActor();
	}
}

void AWTBreakableBlockActor::Tick(float DeltaTime)
{
	// 되감기 캐시 재생중일 때
	if (bIsRestoring && CacheManager)
	{
		float RewindSpeed = 1.f;
		CurrentRestoringTime -= DeltaTime * RewindSpeed;
		CurrentRestoringTime = FMath::Clamp(CurrentRestoringTime, 0.f, MaxCacheTime);
		CacheManager->SetCurrentTime(CurrentRestoringTime);

		if (CurrentRestoringTime <= 0.0f)
		{
			bIsRestoring = false;
			bIsDestroyed = false;

			GCComponent->SetSimulatePhysics(true);
		}
	}
}