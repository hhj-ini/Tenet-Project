// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WTSkillArea.generated.h"

UCLASS()
class WTIIN_API AWTSkillArea : public AActor
{
	GENERATED_BODY()
	
public:	
	AWTSkillArea();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	void InitializeSkillArea(AActor* InOwner, class UMaterialInstance* BaseMaterial, float InSkillRadius, float InLifeTime, FName InEffectType);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	AActor* SkillOwner                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     ;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	class USphereComponent* CollisionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	class UStaticMeshComponent* BaseVisualComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	class UMaterialInstanceDynamic* DynamicMaterial;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	float SkillRadius;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	float LifeTime;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	FName EffectType;

	UPROPERTY()
	TSet<AActor*> DetectedActors;

	FTimerHandle PlayerDetectionTimer;

	UPROPERTY()
	int32 DetectionCount = 0;

	UFUNCTION()
	void PrintDetectedPlayers();

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);	

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
					  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

};
