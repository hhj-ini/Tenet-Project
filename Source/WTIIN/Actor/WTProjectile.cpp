// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "Interface/WTProjectileInterface.h"


// Sets default values
AWTProjectile::AWTProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>("Projectile Mesh");
	RootComponent = ProjectileMesh;

	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>("Projectile Movement Component");
	ProjectileMovementComponent->InitialSpeed = ProjectileInitialSpeed;
	ProjectileMovementComponent->MaxSpeed = ProjectileMaxSpeed;
	ProjectileMovementComponent->ProjectileGravityScale = 0.f;
}

// Called when the game starts or when spawned
void AWTProjectile::BeginPlay()
{
	AActor::BeginPlay();

	InitialLocation = GetActorLocation();

	ProjectileMesh->OnComponentHit.AddDynamic(this, &AWTProjectile::OnHit);
	UE_LOG(LogTemp, Warning, TEXT("Projectile Spawned"));
}

// Called every frame
void AWTProjectile::Tick(float DeltaTime)
{
	AActor::Tick(DeltaTime);

	CheckMovedDistance();
}

void AWTProjectile::SetMaxRange(float Range)
{
	MaxRange = Range;
	UE_LOG(LogTemp, Warning, TEXT("Projectile Range: %f"), MaxRange);
}

void AWTProjectile::SetDamage(float _Damage)
{
	Damage = _Damage;
	UE_LOG(LogTemp, Warning, TEXT("Projectile Damage: %f"), Damage);

}

void AWTProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	AActor* MyOwner = GetOwner();

	if (OtherActor && OtherActor != this && OtherActor != GetOwner())
	{
		UGameplayStatics::ApplyDamage(OtherActor, Damage, MyOwner->GetInstigatorController(), this, UDamageType::StaticClass());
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

