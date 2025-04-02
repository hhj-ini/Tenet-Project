// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBreakableBlockActor.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"
#include "Physics/WTCollision.h"


AWTBreakableBlockActor::AWTBreakableBlockActor()
{
	GetGeometryCollectionComponent()->SetSimulatePhysics(true);
	GetGeometryCollectionComponent()->SetCollisionProfileName(CPROFILE_WTBREAKABLEACTOR);
	GetGeometryCollectionComponent()->SetNotifyRigidBodyCollision(true);
}

void AWTBreakableBlockActor::DestroyActor(FVector HitLocation)
{
}

void AWTBreakableBlockActor::RestoreActor()
{
}

void AWTBreakableBlockActor::BeginPlay()
{
	Super::BeginPlay();

	GetGeometryCollectionComponent()->OnComponentHit.AddDynamic(this, &AWTBreakableBlockActor::OnHit);
}

void AWTBreakableBlockActor::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (IsValid(OtherActor))
	{
		UE_LOG(LogTemp, Warning, TEXT("AWTBreakableBlockActor::OnHit - Other Actor is invalid!"));
	}

	HitNumber++;
	UE_LOG(LogTemp, Warning, TEXT("AWTBreakableBlockActor::OnHit Called"));

	if (HitNumber == 2)
	{
		IsDestroyed = true;
		DestroyActor(Hit.ImpactPoint);
	}
}
