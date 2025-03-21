// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "Actor/WTForcePortal.h" // 포탈 클래스 포함
#include "WTCharacterForce.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterForce : public AWTCharacterPlayerRanged
{
	GENERATED_BODY()

public:
	AWTCharacterForce();

protected:
    // 포탈 참조 변수 (포탈 A와 B)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal")
    AWTForcePortal* PortalA;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Portal")
    AWTForcePortal* PortalB;

    // 포탈을 배치하는 함수 (예: 스킬 사용 시 호출)
    UFUNCTION(BlueprintCallable, Category = "Portal")
    void DeployPortal(FVector SpawnLocation);

    // 포탈이 파괴되었을 때 호출되는 콜백 함수
    UFUNCTION()
    void OnPortalDestroyed(AActor* DestroyedActor);

protected:
    // Force 스킬 구현
    virtual void ExecuteSkill() override;

public:
    // 텔레포트 기능: Force 캐릭터는 포탈 간 이동 가능하도록 구현
    virtual void TeleportThroughPortal(AWTForcePortal* EnteredPortal) override;

protected:
    // 연속 텔레포트를 방지하기 위한 플래그 및 재설정 함수
    bool bCanTeleport;
    void ResetTeleport() override;
};
