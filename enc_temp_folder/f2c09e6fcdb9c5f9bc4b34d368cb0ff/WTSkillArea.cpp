#include "WTSkillArea.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Character.h"
#include "Engine/Engine.h"


AWTSkillArea::AWTSkillArea()
{
	PrimaryActorTick.bCanEverTick = false;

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
}

void AWTSkillArea::BeginPlay()
{
	Super::BeginPlay();
	SetLifeSpan(LifeTime);

	GetWorldTimerManager().SetTimer(PlayerDetectionTimer, this, &AWTSkillArea::PrintDetectedPlayers, 1.0f, true);
}

void AWTSkillArea::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	GetWorldTimerManager().ClearTimer(PlayerDetectionTimer);
}

void AWTSkillArea::PrintDetectedPlayers()
{
	DetectionCount++;

	if (GEngine)
	{
		FString DetectedList;
		for (AActor* Actor : DetectedActors)
		{
			DetectedList += Actor->GetName() + TEXT(", ");
		}

		GEngine->AddOnScreenDebugMessage(-1, 1.1f, FColor::Green,
			FString::Printf(TEXT("[%d] Detected Players: %s"), DetectionCount, *DetectedList));
	}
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

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Blue,
			FString::Printf(TEXT("Skill Area Initialized: Radius = %.2f, LifeTime = %.2f"), SkillRadius, LifeTime));
	}
}

void AWTSkillArea::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == SkillOwner)
		return;

	DetectedActors.Add(OtherActor);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow,
			FString::Printf(TEXT("%s entered the skill area."), *OtherActor->GetName()));
	}
}

void AWTSkillArea::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	//if (!OtherActor || OtherActor == SkillOwner)
	//	return;

	//DetectedActors.Remove(OtherActor);

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red,
			FString::Printf(TEXT("%s left the skill area."), *OtherActor->GetName()));
	}
}
