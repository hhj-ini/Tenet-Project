// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorProjectile/WTProjectileLinear.h"
#include "Interface/WTRestoreBlockInterface.h"

// Niagara
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"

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

protected:
	UFUNCTION()
	void OnHitRico(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
	
	virtual EWTSkillType GetSkillType() override;

protected:
	// 발사 시 점화할 Niagara 컴포넌트
	UPROPERTY(VisibleAnywhere, Category = "VFX")
	UNiagaraComponent* FireEffectComponent;

	UPROPERTY(VisibleAnywhere, Category = "VFX")
	UNiagaraSystem* HitEffect;

	virtual void SpawnHitEffect() override;
};
