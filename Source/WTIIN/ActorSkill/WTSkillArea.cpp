// WTSkillArea.cpp
#include "WTSkillArea.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Character.h"
#include "Engine/Engine.h"
#include "ActorSkill/WTFreezeSkillEffect.h" // 디폴트 효과 헤더

#include "WTIIN.h"	// 로그 확인용

AWTSkillArea::AWTSkillArea()
{
	PrimaryActorTick.bCanEverTick = true;

	if (HasAuthority())
	{
		// Collision Component
		CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
		RootComponent = CollisionComponent;
		CollisionComponent->InitSphereRadius(300.f);
		CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		CollisionComponent->SetCollisionObjectType(ECC_WorldDynamic);
		CollisionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
		CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
		CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &AWTSkillArea::OnOverlapBegin);
		CollisionComponent->OnComponentEndOverlap.AddDynamic(this, &AWTSkillArea::OnOverlapEnd);
	}

	// Basic Mesh Setting
	BaseVisualComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseVisualComponent"));
	BaseVisualComponent->SetupAttachment(RootComponent);
	BaseVisualComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		BaseVisualComponent->SetStaticMesh(SphereMesh.Object);
	}

	// Default Settings
	SkillRadius = 300.f;
	LifeTime = 5.f;
	EffectType = "None";
	bDebugEnabled = true;
}

void AWTSkillArea::BeginPlay()
{
	Super::BeginPlay();
	SetLifeSpan(LifeTime);

	// 영역 생성 후 짧은 지연을 준 뒤 겹치는 액터들을 체크합니다.
	if (HasAuthority())
	{
		FTimerHandle DelayHandle;
		GetWorldTimerManager().SetTimer(DelayHandle, [this]()
			{
				TArray<AActor*> OverlappingActors;
				CollisionComponent->GetOverlappingActors(OverlappingActors);

				for (AActor* Actor : OverlappingActors)
				{
					// 스킬 사용자는 효과 적용 대상에서 제외
					if (Actor && Actor != SkillOwner)
					{
						DetectedActors.Add(Actor);
						for (UWTSkillStatusEffect* Effect : SkillEffects)
						{
							if (Effect)
							{
								Effect->ApplyEffect(Actor);
							}
						}
					}
				}
			}, 0.1f, false);
	}

	if (bDebugEnabled)
	{
		GetWorldTimerManager().SetTimer(PlayerDetectionTimer, this, &AWTSkillArea::PrintDetectedPlayers, 1.0f, true);
	}
}

void AWTSkillArea::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 영역에 있는 모든 액터에 대해, 등록된 모든 효과를 매 프레임 실행
	for (AActor* Actor : DetectedActors)
	{
		for (UWTSkillStatusEffect* Effect : SkillEffects)
		{
			if (Effect)
			{
				Effect->TickEffect(Actor, DeltaTime);
			}
		}
	}
}

void AWTSkillArea::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	GetWorldTimerManager().ClearTimer(PlayerDetectionTimer);
}

void AWTSkillArea::PrintDetectedPlayers()
{
	/*if (HasAuthority())
	{
		DetectionCount++;
		TArray<AActor*> ActorsToRemove;

		FString DetectedList;
		for (AActor* Actor : DetectedActors)
		{
			if (!IsValid(Actor))
			{
				ActorsToRemove.Add(Actor);
			}
			else
			{
				DetectedList += Actor->GetName() + TEXT(", ");
			}
		}
		for (AActor* Actor : ActorsToRemove)
		{
			DetectedActors.Remove(Actor);
		}

		if (bDebugEnabled && GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 1.1f, FColor::Green,
				FString::Printf(TEXT("[%d] Detected Players: %s"), DetectionCount, *DetectedList));
		}
	}*/
}

void AWTSkillArea::SetSkillEffectClasses(const TArray<TSubclassOf<UWTSkillStatusEffect>>& NewClasses)
{
	SkillEffectClasses = NewClasses;
}

void AWTSkillArea::InitializeSkillArea(AActor* InOwner, UMaterialInstance* BaseMaterial, float InSkillRadius, float InLifeTime, FName InEffectType)
{
	SkillOwner = InOwner;
	SkillRadius = InSkillRadius;
	LifeTime = InLifeTime;
	EffectType = InEffectType;

	CollisionComponent->SetSphereRadius(SkillRadius);
	float ScaleFactor = SkillRadius / 50.f;
	BaseVisualComponent->SetWorldScale3D(FVector(ScaleFactor));

	if (BaseMaterial)
	{
		DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		BaseVisualComponent->SetMaterial(0, DynamicMaterial);
	}

	// 만약 SkillEffectClasses가 비어있다면 디폴트 Freeze 효과를 추가
	if (SkillEffectClasses.Num() == 0)
	{
		SkillEffectClasses.Add(UWTFreezeSkillEffect::StaticClass());
	}

	// 각 효과 클래스로부터 인스턴스를 생성
	for (TSubclassOf<UWTSkillStatusEffect> EffectClass : SkillEffectClasses)
	{
		if (EffectClass)
		{
			UWTSkillStatusEffect* EffectInstance = NewObject<UWTSkillStatusEffect>(this, EffectClass);
			if (EffectInstance)
			{
				SkillEffects.Add(EffectInstance);
			}
		}
	}

	if (bDebugEnabled && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Blue,
			FString::Printf(TEXT("Skill Area Initialized: Radius = %.2f, LifeTime = %.2f"), SkillRadius, LifeTime));
	}
}

void AWTSkillArea::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("HasAuthority: %s"), HasAuthority() ? TEXT("True") : TEXT("False"));
		// 스킬 사용자는 제외합니다.
		if (OtherActor == SkillOwner)
		{
			return;
		}


		DetectedActors.Add(OtherActor);

		// 영역에 들어온 대상에 대해 모든 효과를 적용합니다.
		for (UWTSkillStatusEffect* Effect : SkillEffects)
		{
			if (Effect)
			{
				Effect->ApplyEffect(OtherActor);
			}
		}

		if (bDebugEnabled && GEngine)
		{
			if (HasAuthority())
			{
				UE_LOG(LogWTNetwork, Log, TEXT("Server - %s"), Log_GetFuncName);
			}
			else
			{
				UE_LOG(LogWTNetwork, Log, TEXT("Client - %s"), Log_GetFuncName);
			}
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow,
				FString::Printf(TEXT("%s entered the skill area."), *OtherActor->GetName()));
			UE_LOG(LogTemp, Log, TEXT("%s %s"), *OtherActor->GetName(), TEXT("entered the skill area."));
		}
	}
}


void AWTSkillArea::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (HasAuthority())
	{

		UE_LOG(LogTemp, Log, TEXT("HasAuthority: %s"), HasAuthority() ? TEXT("True") : TEXT("False"));
		// 스킬 사용자는 제거 시에도 무시합니다.
		if (OtherActor == SkillOwner)
		{
			return;
		}


		DetectedActors.Remove(OtherActor);

		// 영역을 벗어나는 대상에 대해 모든 효과를 제거합니다.
		for (UWTSkillStatusEffect* Effect : SkillEffects)
		{
			if (Effect)
			{
				Effect->RemoveEffect(OtherActor);
			}
		}

		if (bDebugEnabled && GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow,
				FString::Printf(TEXT("%s left the skill area."), *OtherActor->GetName()));
			UE_LOG(LogTemp, Log, TEXT("%s %s"), *OtherActor->GetName(), TEXT("left the skill area."));
		}
	}
}