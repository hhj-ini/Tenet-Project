// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WTForcePortal.generated.h"

UCLASS()
class WTIIN_API AWTForcePortal : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWTForcePortal();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

protected:
	// 디버깅용 포탈 메쉬 컴포넌트 (0.5×0.5×0.5m 크기의 박스)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal")
	UStaticMeshComponent* PortalMesh;

	// 포탈이 받은 피해 횟수 (4회 이상이면 파괴)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Portal")
	int32 DamageCount;

	// 최대 피해 횟수 (4번)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Portal")
	int32 MaxDamage;

};
