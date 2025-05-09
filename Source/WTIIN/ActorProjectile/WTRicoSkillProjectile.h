// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActorProjectile/WTProjectileLinear.h"
#include "Interface/WTRicoSkillProjectileInterface.h"
#include "WTRicoSkillProjectile.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTRicoSkillProjectile : public AWTProjectileLinear, public IWTRicoSkillProjectileInterface
{
	GENERATED_BODY()
	
public:
	AWTRicoSkillProjectile();
	
	virtual bool IsRicoProjectile() const override { return true; }
};
