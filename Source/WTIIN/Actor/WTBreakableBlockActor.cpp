#include "Actor/WTBreakableBlockActor.h"
#include "Physics/WTCollision.h"

#include "Kismet/GameplayStatics.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"
#include "PhysicsProxy/GeometryCollectionPhysicsProxy.h"

#include "Chaos/CacheManagerActor.h"
#include "Chaos/CacheCollection.h"
#include "Chaos/ChaosCache.h"
#include "Actor/WTRecordActor.h"

//#include "GeometryCacheComponent.h"
//#include "GeometryCache.h"

UGeometryCollectionComponent* AWTBreakableBlockActor::TemplateGCComponent = nullptr;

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

	// Cache Collection 설정
	static ConstructorHelpers::FObjectFinder<UChaosCacheCollection> FoundCacheCollection(TEXT("/Game/WTIIN/Chaos/CC_BreakableBlock.CC_BreakableBlock"));
	if (FoundCacheCollection.Succeeded())
	{
		CacheCollection = FoundCacheCollection.Object;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("CC not found"));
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
	if (CacheManager && CacheManager->CacheCollection && GCComponent)
	{
		CacheManager->CacheMode = ECacheMode::Play;
		CacheManager->SetStartTime(0.f);

		// CacheManager->TickActor(0.f, LEVELTICK_All, CacheManager->PrimaryActorTick);
	}
}

void AWTBreakableBlockActor::RestoreActor()
{
	bIsRestoring = true;
}

void AWTBreakableBlockActor::BeginPlay()
{
	Super::BeginPlay();

	//// ARecordActor의 GCComponent 가져오기
	//AWTRecordActor* DefaultRecord = Cast<AWTRecordActor>(AWTRecordActor::StaticClass()->GetDefaultObject());
	//if (!DefaultRecord || !DefaultRecord->GetGeometryCollectionComponent())
	//{
	//	UE_LOG(LogTemp, Error, TEXT("Failed to find ARecordActor or its GCComponent"));
	//	return;
	//}

	//// GCComponent 복제본 생성
	//UGeometryCollectionComponent* SourceGC = DefaultRecord->GetGeometryCollectionComponent();
	//GCComponent = NewObject<UGeometryCollectionComponent>(this);
	//// GCComponent = DuplicateObject<UGeometryCollectionComponent>(SourceGC, this);
	//if (!GCComponent)
	//{
	//	UE_LOG(LogTemp, Error, TEXT("Failed to duplicate GCComponent"));
	//	return;
	//}
	//if (!TemplateGCComponent)

	if (!TemplateGCComponent)
	{
		AWTRecordActor* RecordCDO = Cast<AWTRecordActor>(AWTRecordActor::StaticClass()->GetDefaultObject());
		UGeometryCollectionComponent* RecordGC = RecordCDO->GetGeometryCollectionComponent();

		if (RecordGC)
		{
			// 캐시와 연결된 GCComponent를 복제
			TemplateGCComponent = DuplicateObject<UGeometryCollectionComponent>(RecordGC, GetTransientPackage());
		}
	}

	if (TemplateGCComponent)
	{
		GCComponent = DuplicateObject<UGeometryCollectionComponent>(TemplateGCComponent, this);
		GCComponent->RegisterComponent();
		GCComponent->AttachToComponent(RootComponent, FAttachmentTransformRules::KeepRelativeTransform);
		GCComponent->SetRelativeTransform(FTransform::Identity);
	}

	// 충돌 및 물리 설정
	GCComponent->SetNotifyRigidBodyCollision(true);
	GCComponent->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOR);
	GCComponent->SetSimulatePhysics(true);

	// 4. CacheManager 생성 및 연결
	CacheManager = GetWorld()->SpawnActor<AChaosCacheManager>();
	if (CacheManager && CacheCollection && GCComponent)
	{
		CacheManager->CacheCollection = CacheCollection;
		CacheManager->FindOrAddObservedComponent(GCComponent);
		CacheManager->CacheMode = ECacheMode::None;

		MaxCacheTime = CacheCollection->GetMaxDuration();
	}

	BeginTime = GetWorld()->GetTimeSeconds();

	//

	//GetGeometryCollectionComponent()->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnHit);

	//// Geometry Collection 적용
	//GetGeometryCollectionComponent()->SetRestCollection(GeometryAsset);

	//// 물리 시뮬레이션 활성화
	//GCComponent->SetSimulatePhysics(true);

	//// Cache Manager Spawn
	//CacheManager = GetWorld()->SpawnActor<AChaosCacheManager>();

	//if (CacheManager && GCComponent)
	//{
	//	// 대상 컴포넌트 등록
	//	CacheManager->FindOrAddObservedComponent(GCComponent);
	//	CacheManager->CacheMode = ECacheMode::None;

	//	// UE_LOG(LogTemp, Warning, TEXT("Geometry Collection Component is registered"));
	//}

	//CacheManager->CacheCollection = CacheCollection;
	//if (!CacheManager)
	//{
	//	UE_LOG(LogTemp, Warning, TEXT("CacheManager not initialized"));
	//}

	//BeginTime = GetWorld()->GetTimeSeconds();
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
		CacheManager->SetStartTime(CurrentRestoringTime);

		if (CurrentRestoringTime <= 0.0f)
		{
			bIsRestoring = false;
			bIsDestroyed = false;

			GCComponent->SetSimulatePhysics(true);
		}
	}
}