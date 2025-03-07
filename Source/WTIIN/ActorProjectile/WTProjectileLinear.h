// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorProjectile/WTProjectile.h"
#include "WTProjectileLinear.generated.h"

UCLASS()
class WTIIN_API AWTProjectileLinear : public AWTProjectile
{
    GENERATED_BODY()

public:
    AWTProjectileLinear();

    virtual void Tick(float DeltaTime) override;
};