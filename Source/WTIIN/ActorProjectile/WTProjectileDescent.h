// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorProjectile/WTProjectile.h"
#include "WTProjectileDescent.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTProjectileDescent : public AWTProjectile
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

private:
	float Velocity = 300.f;
	float ElapsedTime = 0.f;
	FVector InitialForwardVector;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float CurveAmplitude = 100.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float CurveFrequency = 6.f;
};
