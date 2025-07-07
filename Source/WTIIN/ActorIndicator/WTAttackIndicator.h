// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Character/WTCharacterBase.h"
#include "WTEnum.h"
#include "WTAttackIndicator.generated.h"

UCLASS()
class WTIIN_API AWTAttackIndicator : public AActor
{
	GENERATED_BODY()
	
public:	
	AWTAttackIndicator();

    /** Rectangle/Box: Plane 메시 */
    UPROPERTY(VisibleAnywhere, Category = "Indicator")
    UStaticMeshComponent* PlaneMesh;

    /** Sector: 커스텀 디스크/부채꼴 메시 */
    UPROPERTY(VisibleAnywhere, Category = "Indicator")
    UStaticMeshComponent* SectorMesh;

    /** 초기화 & 분기 처리
     *  @param InRectW    Rectangle 모드 너비
     *  @param InRectD    Rectangle 모드 깊이
     *  @param InInnerR   Sector 모드 InnerRadius
     *  @param InOuterR   Sector 모드 OuterRadius
     *  @param InAngle    Sector 모드 AngleDeg
     */
    void InitIndicator(EIndicatorShape Shape,
        float InRectW, float InRectD,
        float InInnerR, float InOuterR, float InAngle,
        AWTCharacterBase* InOwner);

    /** 드래그 중 위치/회전 업데이트
     *  @param OwnerLoc  캐릭터 바닥 위치
     *  @param YawDeg    바라볼 Yaw 각도
     */
    void UpdateIndicator(const FVector& OwnerLoc, float YawDeg);

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;

private:
    // 내부 저장용
    EIndicatorShape IndicatorShape;
    float RectWidth, RectDepth;
    float InnerRadius, OuterRadius, AngleDeg;

    UPROPERTY()
    AWTCharacterBase* OwningCharacter = nullptr;
};
