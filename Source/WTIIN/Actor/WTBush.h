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

    // 공격시 드러내게 할 트리거 함수(지속시간 초 단위)
    void RevealForAttack(class AWTCharacterBase* Attacker, float Duration);



    // 해당 캐릭터가 이 부쉬의 OverlapVolume과 오버랩 중인지 반환  
    bool IsCharacterOverlapping(const AWTCharacterBase* Char) const;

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

    void SetBushOpacity(float NewOpacity);

    // 입장/퇴장 시 실행
    void ApplyEnter(AWTCharacterBase* Char);
    void ApplyExit(AWTCharacterBase* Char);

    // 아래 RevealBush 함수와 HideCharacter 함수는 MulticastRPC 함수의 내용 로컬화
    //  bHide 대신 Attacker 파라미터를 받아, 공격자와 내 팀이 다를 때만 투명도를 변경
    void RevealBush(AWTCharacterBase* Attacker, float NewOpacity);
    // 상대팀 캐릭터 숨김/보이기용
    void HideCharacter(AWTCharacterBase* Char, bool bHide);

// RPCs
protected:
    // 로컬 클라이언트에서만 부쉬 투명도 변경
    UFUNCTION(Client, Reliable)
    void ClientRPCSetBushOpacity(float NewOpacity);
    void ClientRPCSetBushOpacity_Implementation(float NewOpacity);

    // 상대팀 캐릭터 숨김/보이기용 Multicast RPC
    UFUNCTION(NetMulticast, Reliable)
    void MulticastRPCHideCharacter(AWTCharacterBase* Char, bool bHide);
    void MulticastRPCHideCharacter_Implementation(AWTCharacterBase* Char, bool bHide);

    // 부쉬 메시 투명도 전파용 Multicast RPC
    UFUNCTION(NetMulticast, Reliable)
    void MulticastRPCSetBushOpacity(float NewOpacity);
    void MulticastRPCSetBushOpacity_Implementation(float NewOpacity);

    // bHide 대신 Attacker 파라미터를 받아, 공격자와 내 팀이 다를 때만 투명도를 변경
    UFUNCTION(NetMulticast, Reliable)
    void MulticastRPCRevealBush(AWTCharacterBase* Attacker, float NewOpacity);
};
