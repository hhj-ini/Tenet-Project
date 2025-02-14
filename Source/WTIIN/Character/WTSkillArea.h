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
	// Sets default values for this actor's properties
	AWTSkillArea();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	// 영역 초기화 함수
	// InOwner : 스킬 사용 캐릭터, BaseMaterial : 동적 머티리얼의 기본 자산, InSkillRadius, InLifeTime, InEffectType : 캐릭터가 선택한 효과 타입	
	void InitializeSkillArea(AActor* InOwner, class UMaterialInstance* BaseMaterial, float InSkillRadius, float InLifeTime, FName InEffectType);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	AActor* SkillOwner;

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

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
						bool bFromSweep, const FHitResult& SweepResult);	

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
					  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

};
