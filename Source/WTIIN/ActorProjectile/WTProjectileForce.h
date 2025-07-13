// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorProjectile/WTProjectileLinear.h"

// Niagara
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"

#include "WTProjectileForce.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTProjectileForce : public AWTProjectileLinear
{
	GENERATED_BODY()

public:
	AWTProjectileForce();

	virtual void BeginPlay() override;

protected:
	// 발사 시 점화할 Niagara 컴포넌트
	UPROPERTY(VisibleAnywhere, Category = "VFX")
	UNiagaraComponent* FireEffectComponent;

	UPROPERTY(VisibleAnywhere, Category = "VFX")
	UNiagaraSystem* HitEffect;
	
	virtual void SpawnHitEffect() override;
};
