// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WTRespawnCircle.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRespawnCircleExpired);

UCLASS()
class WTIIN_API AWTRespawnCircle : public AActor
{
	GENERATED_BODY()
	
public:
	AWTRespawnCircle();

	// 원형 액터가 소멸되기 직전에 방송할 델리게이트
	UPROPERTY(BlueprintAssignable)
	FOnRespawnCircleExpired OnExpired;

protected:
	virtual void BeginPlay() override;

	// 액터가 소멸될 때 델리게이트 호출
	virtual void Destroyed() override;

	// 충돌 영역 박스를 위한 컴포넌트 추가
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
	class UBoxComponent* BoxComponent;

	// Mesh Component 등 다른 컴포넌트도 선언되어 있을 것입니다.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Mesh")
	class UStaticMeshComponent* MeshComp;

};
