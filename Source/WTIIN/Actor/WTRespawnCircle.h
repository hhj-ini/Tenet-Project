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

	// 충돌이 없는 원형 컴포넌트 (예: USphereComponent)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	class USphereComponent* SphereComponent;

	// 액터가 소멸될 때 델리게이트 호출
	virtual void Destroyed() override;

};
