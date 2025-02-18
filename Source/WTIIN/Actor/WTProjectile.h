// Fill out your copyright notice in the Description page of Project Settings.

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
	// Sets default values for this actor's properties
	AWTProjectile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	virtual void SetMaxRange(float _Range) override;
	virtual void SetDamage(float _Damage) override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<UStaticMeshComponent> ProjectileMesh;

	UPROPERTY(VisibleAnywhere, Category = "Components")
	TObjectPtr<class UProjectileMovementComponent> ProjectileMovementComponent;

	UPROPERTY(EditAnywhere, Category = "Components")
	float ProjectileInitialSpeed = 1000.f;

	UPROPERTY(EditAnywhere, Category = "Components")
	float ProjectileMaxSpeed = 1000.f;

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

private:
	FVector InitialLocation;
	float MaxRange;
	float Damage = 30.f;

	void CheckMovedDistance();
};
