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

    // Overlap 캐시와 RPC를 위해 복제
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
protected:
	virtual void BeginPlay() override;
	
    // 시각용 메쉬 (투명도 조절 적용할)
    UPROPERTY(VisibleAnywhere, Category = "Bush")
    UStaticMeshComponent* BushMesh;

    // 다이나믹 머티리얼 인스턴스
    UPROPERTY()
    UMaterialInstanceDynamic* DynamicMat;

    // 오버랩 볼륨
    UPROPERTY(VisibleAnywhere, Category = "Bush")
    UBoxComponent* OverlapVolume;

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

    // 입장/퇴장 시 실행
    void ApplyEnter(AWTCharacterBase* Char);
    void ApplyExit(AWTCharacterBase* Char);

// RPCs
protected:
    // 로컬 클라이언트에서만 부쉬 투명도 변경
    UFUNCTION(Client, Reliable)
    void ClientRPCSetBushOpacity(float NewOpacity);
    void ClientRPCSetBushOpacity_Implementation(float NewOpacity);

    // 상대팀 캐릭터 숨김/보이기 (모든 클라이언트에 전파)
    UFUNCTION(NetMulticast, Reliable)
    void MulticastRPCHideCharacter(AWTCharacterBase* Char, bool bHide);
    void MulticastRPCHideCharacter_Implementation(AWTCharacterBase* Char, bool bHide);
};
