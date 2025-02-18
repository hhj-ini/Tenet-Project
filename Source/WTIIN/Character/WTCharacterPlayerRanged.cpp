// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterPlayerRanged.h"
#include "EnhancedInputComponent.h"
#include "Interface/WTProjectileInterface.h"

AWTCharacterPlayerRanged::AWTCharacterPlayerRanged()
{
	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>("Projectile Spawn Point");
	ProjectileSpawnPoint->SetupAttachment(RootComponent);
}

void AWTCharacterPlayerRanged::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWTCharacterPlayerRanged::Attack()
{
	if (ProjectileClass)
	{
		AActor* SpawnedProjectile = GetWorld()->SpawnActor<AActor>(ProjectileClass,
			ProjectileSpawnPoint->GetComponentLocation(),
			ProjectileSpawnPoint->GetComponentRotation());

		if (SpawnedProjectile) 
		{
			SpawnedProjectile->SetOwner(this);
		}

		IWTProjectileInterface* ProjectileInterface = Cast<IWTProjectileInterface>(SpawnedProjectile);
		if (ProjectileInterface)
		{
			ProjectileInterface->SetMaxRange(MaxRange);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Invalid ProjectileInterface"));
		}
	}
}
