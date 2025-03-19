// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorProjectile/WTProjectile.h"
#include "WTProjectileSig.generated.h"

UCLASS()
class WTIIN_API AWTProjectileSig : public AWTProjectile
{
	GENERATED_BODY()

public:
	AWTProjectileSig();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// OnHit 함수 선언 (부모와 동일한 시그니처)
	UFUNCTION()
	virtual void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

protected:
	FVector StartLocation;

	// 최종 목표 위치 (플레이어 컨트롤러의 GetFinalAttackIndicatorLocation() 결과)
	FVector TargetLocation;

	// 발사체가 비행할 시간 (초)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile")
	float FlightTime;

	// 초기 속도 (BeginPlay에서 계산)
	FVector InitialVelocity;

	// Tick 함수에서 누적되는 경과 시간
	float CurrentTime;

	// 중력 값 (Unreal 단위: cm/s²)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile")
	FVector Gravity;
};
