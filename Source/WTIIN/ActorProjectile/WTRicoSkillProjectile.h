// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorProjectile/WTProjectileLinear.h"
#include "Interface/WTRestoreBlockInterface.h"
#include "WTRicoSkillProjectile.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTRicoSkillProjectile : public AWTProjectileLinear, public IWTRestoreBlockInterface
{
	GENERATED_BODY()
	
public:
	AWTRicoSkillProjectile();

	virtual void BeginPlay() override;

private:
	FVector PreviousLocation;
	void RestoreBlock();
	FTimerHandle RestoreHandle;

protected:
	UFUNCTION()
	void OnHitRico(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	
	virtual bool IsRicoProjectile() const override { return true; }
};
