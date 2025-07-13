#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interface/WTProjectileInterface.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"  // 추가
#include "WTProjectile.generated.h"

UCLASS(Blueprintable)

class WTIIN_API AWTProjectile : public AActor, public IWTProjectileInterface
{
    GENERATED_BODY()

public:
    AWTProjectile();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    virtual void SetMaxRange(float Range) override;
    virtual void SetDamage(float Damage) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile")
    FVector InitialVelocity;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category = "Projectile")
    float ProjectileSpeed;

protected:
    // 충돌 처리를 위한 원형 Sphere 컴포넌트
    UPROPERTY(Blueprintable, VisibleAnywhere, Category = "Components")
    TObjectPtr<USphereComponent> ProjectileSphere;

    // 시각적인 표현을 위한 Static Mesh 컴포넌트
    UPROPERTY(Blueprintable, VisibleAnywhere, Category = "Components")
    TObjectPtr<UStaticMeshComponent> ProjectileMesh;

    FVector InitialLocation;
    float MaxRange;
    float ProjDamage;

    void CheckMovedDistance();

protected:
    // 투사체 중복 충돌처리 방지용 변수
    bool bHasHit = false;

    // 충돌 시점의 Hit 정보를 넘겨받아 이펙트를 스폰하는 훅
    virtual void SpawnHitEffect() {}

public:
    UFUNCTION()
    virtual void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
