// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorProjectile/WTProjectile.h"

// Niagara
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"

#include "WTProjectileSig.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTProjectileSig : public AWTProjectile
{
	GENERATED_BODY()

public: 
	AWTProjectileSig();

	virtual void BeginPlay() override; 
	virtual void Tick(float DeltaTime) override;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

protected: 
	FVector StartLocation;

	// 최종 목표 위치 (플레이어 컨트롤러의 GetFinalAttackIndicatorLocation() 결과)
	UPROPERTY(Replicated);
	FVector TargetLocation;

	// FlightTime 동안 이동하도록 할 비행 시간 (초 단위, 필요에 따라 조정)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile")
	float FlightTime;

	// 초기 속도 (BeginPlay에서 계산)
	FVector InitialVelocity;

	// 중력 값 (Unreal 단위: cm/s², 기본값 -980)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile")
	FVector Gravity;

	bool bHasHit = false;

	float AccumulatedDistance = 0.f;
	float TotalDistance = 0.f;

protected:
	// DoT Area를 생성하는 함수
	void SpawnDamageArea();

	UFUNCTION()
	void OnAreaEffectFinished(UNiagaraComponent* FinishedComponent);

	UFUNCTION()
	void OnHitSig(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	// 모든 인스턴스가 공유하는 캐시된 머티리얼 (첫 번째 생성 시 로드)
	static UMaterialInstance* StaticCachedBaseMaterial;

public:
	void SetTargetLocation(FVector InVector);

private:
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCSpawnArea();

protected:
	// 발사 시 점화할 Niagara 컴포넌트
	UPROPERTY(VisibleAnywhere, Category = "VFX")
	UNiagaraComponent* FireEffectComponent;

	UPROPERTY(VisibleAnywhere, Category = "VFX")
	UNiagaraSystem* HitEffect;

	UPROPERTY(EditDefaultsOnly, Category = "VFX")
	UNiagaraSystem* AreaEffect;

	virtual void SpawnHitEffect() override;

// Sound Section
protected:
	UPROPERTY()
	USoundBase* ProjectileBreakSound;
};
