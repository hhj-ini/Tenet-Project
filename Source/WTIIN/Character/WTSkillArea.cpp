#include "WTSkillArea.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Character.h"


AWTSkillArea::AWTSkillArea()
{
	PrimaryActorTick.bCanEverTick = true;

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
}

void AWTSkillArea::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (EffectType == "Debug")
	{
		FString DetectedList;
		for (AActor* Actor : DetectedActors)
		{
			DetectedList += Actor->GetName() + TEXT(", ");
		}

		UE_LOG(LogTemp, Log, TEXT("Skill Area Debug: Detected Players: %s"), *DetectedList);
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
}

void AWTSkillArea::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == SkillOwner)
		return;

	DetectedActors.Add(OtherActor);

	UE_LOG(LogTemp, Log, TEXT("%s entered the skill area."), *OtherActor->GetName());
}

void AWTSkillArea::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor || OtherActor == SkillOwner)
		return;

	DetectedActors.Remove(OtherActor);

	UE_LOG(LogTemp, Log, TEXT("%s left the skill area."), *OtherActor->GetName());
}
