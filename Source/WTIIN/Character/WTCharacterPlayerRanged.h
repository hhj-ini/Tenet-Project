// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayer.h"
#include "WTCharacterPlayerRanged.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterPlayerRanged : public AWTCharacterPlayer
{
	GENERATED_BODY()
	
public:
	AWTCharacterPlayerRanged();
	void BeginPlay();

	UPROPERTY(EditDefaultsOnly, Category = "Attack")
	float MaxRange = 300.f;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	TObjectPtr<USceneComponent> ProjectileSpawnPoint;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<AActor> ProjectileClass;

	void Attack() override;
};
