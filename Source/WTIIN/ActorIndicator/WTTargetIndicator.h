// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Character/WTCharacterBase.h"
#include "WTTargetIndicator.generated.h"


UCLASS()
class WTIIN_API AWTTargetIndicator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWTTargetIndicator();

	// 업데이트 함수: 새로운 월드 위치로 인디케이터를 이동시킵니다.
	UFUNCTION(BlueprintCallable, Category = "Indicator")
	void UpdateLocation(const FVector& NewLocation);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// 시각적 표현용 Static Mesh Component (원판 모양)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Indicator")
	UStaticMeshComponent* MeshComponent;

	// 인디케이터 머티리얼 (반투명 회색)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Indicator")
	UMaterialInterface* IndicatorMaterial;
};
