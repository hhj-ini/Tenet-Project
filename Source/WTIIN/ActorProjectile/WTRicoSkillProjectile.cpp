// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTRicoSkillProjectile.h"
#include "Physics/WTCollision.h"
#include "Actor/WTBreakableBlockActor.h"

AWTRicoSkillProjectile::AWTRicoSkillProjectile()
{
	ProjectileSpeed = 700.0f; // 7 m/s
}

void AWTRicoSkillProjectile::BeginPlay()
{
	Super::BeginPlay();

	PreviousLocation = GetActorLocation();

	GetWorld()->GetTimerManager().SetTimer(
		RestoreHandle,
		FTimerDelegate::CreateUObject(this, &AWTRicoSkillProjectile::RestoreBlock),
		0.285f,
		true
	);
}

void AWTRicoSkillProjectile::RestoreBlock()
{
	FVector Start = PreviousLocation;
	FVector End = GetActorLocation();
	FHitResult Hit;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(300.f);

	bool bHit = GetWorld()->SweepSingleByObjectType(
		Hit, Start, End, FQuat::Identity, CCHANNEL_WTBLOCKCHANNEL, Sphere);

	if (bHit && Hit.GetActor())
	{
		AWTBreakableBlockActor* Block = Cast<AWTBreakableBlockActor>(Hit.GetActor());
		if (Block && Block->IsBroken())
		{
			Block->RequestRestore();
		}
	}
	PreviousLocation = GetActorLocation();
}
