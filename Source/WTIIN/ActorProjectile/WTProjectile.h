#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interface/WTProjectileInterface.h"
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
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void SetMaxRange(float Range) override;
	virtual void SetDamage(float Damage) override;

	FVector InitialVelocity;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> ProjectileMesh;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

protected:
	FVector InitialLocation;
	float MaxRange;
	float ProjDamage;

	void CheckMovedDistance();
};
