// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WTBush.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UMaterialInstanceDynamic;
class UCapsuleComponent;

UCLASS()
class WTIIN_API AWTBush : public AActor
{
	GENERATED_BODY()
	
public:	
	AWTBush();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	
    // 시각용 메쉬 (투명도 조절 적용할)
    UPROPERTY(VisibleAnywhere, Category = "Bush")
    UStaticMeshComponent* BushMesh;

    // 통과 가능한 오버랩 볼륨
    UPROPERTY(VisibleAnywhere, Category = "Bush")
    UBoxComponent* OverlapVolume;

    // 다이나믹 머티리얼 인스턴스
    UPROPERTY()
    UMaterialInstanceDynamic* DynamicMat;

    // 현재 Overlap 중인 캐릭터 저장
    UPROPERTY()
    TArray<TWeakObjectPtr<class AWTCharacterBase>> OverlappingCharacters;

    // "완전 오버랩" 처리가 된 캐릭터 저장
    UPROPERTY()
    TSet<TWeakObjectPtr<class AWTCharacterBase>> ProcessedCharacters;

    // Overlap 이벤트
    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

private:
    // 캡슐이 박스에 완전히 들어왔는지 검사
    bool IsCapsuleFullyInside(class AWTCharacterBase* Char) const;

    // "들어왔을 때" 적용
    void ApplyEnter(AWTCharacterBase* Char);

    // "나갔을 때" 복원
    void ApplyExit(AWTCharacterBase* Char);
};
