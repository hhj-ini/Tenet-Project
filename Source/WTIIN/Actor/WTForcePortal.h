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
	AWTForcePortal();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	// 페어링된 포탈을 가리키는 포인터
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal")
	AWTForcePortal* PairedPortal;

	// Getter 함수
	AWTForcePortal* GetPairedPortal() const { return PairedPortal; }

protected:
	// 오버랩 감지를 위한 박스 컴포넌트 (메쉬와 동일한 크기)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal")
	class UBoxComponent* BoxComponent;

	// 디버깅용 포탈 메쉬 컴포넌트 (0.5×0.5×0.5m 크기의 박스)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal")
	UStaticMeshComponent* MeshComp;

	// 포탈이 받은 피해 횟수 (4회 이상이면 파괴)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Portal")
	int32 DamageCount;

	// 최대 피해 횟수 (4번)
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Portal")
	int32 MaxDamage;

	// 오버랩 이벤트 핸들러
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

// Sound Section
protected:
	UPROPERTY()
	USoundBase* PortalDestroySound;

	UPROPERTY()
	USoundBase* PortalTeleportSound;

	void PlayPortalDestroySound();

	void PlayPortalTeleportSound();

};
