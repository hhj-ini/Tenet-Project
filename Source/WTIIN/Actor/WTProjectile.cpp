#include "Actor/WTProjectile.h"
#include "Kismet/GameplayStatics.h"
#include "Interface/WTProjectileInterface.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Components/CapsuleComponent.h"

// Sets default values
AWTProjectile::AWTProjectile()
{
	PrimaryActorTick.bCanEverTick = true;

	// Mesh 생성 및 Root 설정
	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>("Projectile Mesh");
	RootComponent = ProjectileMesh;
}

// Called when the game starts or when spawned
void AWTProjectile::BeginPlay()
{
	Super::BeginPlay();

	AActor* MyOwner = GetOwner();
	if (MyOwner)
	{
		ProjectileMesh->IgnoreActorWhenMoving(MyOwner, true);
	}

	InitialLocation = GetActorLocation();
	ProjectileMesh->OnComponentHit.AddDynamic(this, &AWTProjectile::OnHit);
	UE_LOG(LogTemp, Warning, TEXT("Projectile Spawned"));
}

// Called every frame
void AWTProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector CurrentLocation = GetActorLocation();
	FVector NewLocation = CurrentLocation + InitialVelocity * DeltaTime;

	FHitResult HitResult;
	// Sweep 옵션을 사용하여 이동 경로상의 충돌 검사
	SetActorLocation(NewLocation, true, &HitResult);

	if (HitResult.bBlockingHit)
	{
		AActor* MyOwner = GetOwner();
		if (HitResult.GetActor() && HitResult.GetActor() != this && HitResult.GetActor() != MyOwner)
		{
			if (UWTCharacterStatComponent* StatComp = HitResult.GetActor()->FindComponentByClass<UWTCharacterStatComponent>())
			{
				StatComp->ApplyDamage(ProjDamage);
			}
		}
		Destroy();
		return;
	}

	CheckMovedDistance();
}


void AWTProjectile::SetMaxRange(float Range)
{
	MaxRange = Range;
	UE_LOG(LogTemp, Warning, TEXT("Projectile Range: %f"), MaxRange);
}

void AWTProjectile::SetDamage(float damage)
{
	ProjDamage = damage;
	UE_LOG(LogTemp, Warning, TEXT("Projectile Damage: %f"), ProjDamage);
}

void AWTProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	AActor* MyOwner = GetOwner();

	if (OtherActor && OtherActor != this && OtherActor != MyOwner)
	{
		if (UWTCharacterStatComponent* StatComp = OtherActor->FindComponentByClass<UWTCharacterStatComponent>())
		{
			StatComp->ApplyDamage(ProjDamage);
		}
		Destroy();
	}
}

void AWTProjectile::CheckMovedDistance()
{
	float MovedDistance = FVector::Dist(InitialLocation, GetActorLocation());
	if (MovedDistance >= MaxRange)
	{
		Destroy();
	}
}
