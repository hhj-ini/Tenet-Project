// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Kismet/GameplayStatics.h"
#include "WTBushCluster.generated.h"

class AWTCharacterBase;

UCLASS()
class WTIIN_API AWTBushCluster : public AActor
{
	GENERATED_BODY()
	
public:	
	AWTBushCluster();

    virtual void PostInitializeComponents() override;
    virtual void Tick(float DeltaTime) override;
    virtual void OnConstruction(const FTransform& Transform) override;
    void BuildInstances();

protected:
    virtual void BeginPlay() override;

public:
    // 검출용 바운딩 박스
    UPROPERTY(VisibleAnywhere, Category = "BushCluster")
    UBoxComponent* ClusterVolume;

    // 부쉬 인스턴스
    UPROPERTY(VisibleAnywhere, Category = "BushCluster")
    UInstancedStaticMeshComponent* BushInstances;

    // 에디터에서 설정 가능한 X/Y 그리드 개수
    UPROPERTY(EditAnywhere, Category = "BushCluster", meta = (ClampMin = "1"))
    int32 GridCountX = 4;

    UPROPERTY(EditAnywhere, Category = "BushCluster", meta = (ClampMin = "1"))
    int32 GridCountY = 3;

private:
    // 내부 연산용 카운트
    int32 CountX;
    int32 CountY;

    // 각 인스턴스 위치 및 불투명도 캐시
    TArray<FVector> InstancePositions;
    TArray<float> InstanceOpacities;

    // 동적 머티리얼
    UPROPERTY()
    UMaterialInstanceDynamic* DynamicMaterial;

    // 오버랩 이벤트
    UFUNCTION()
    void OnClusterBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
    UFUNCTION()
    void OnClusterEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

    // 페이드 처리
    bool ComputeCellIndex(const FVector& WorldLocation, int32& OutX, int32& OutY) const;
    void RefreshInstanceColors();

private:
    UPROPERTY()
    TArray<TWeakObjectPtr<AWTCharacterBase>> OverlappingCharacters;  // 부분 충돌 캐시
    UPROPERTY()
    TSet<TWeakObjectPtr<AWTCharacterBase>> ProcessedCharacters;      // 이미 완전 오버랩 처리된 캐시

    FTimerHandle ProcessedCharactersManageHandle; // 완전 충돌 검사 타이머

    static constexpr float DefaultOpacity = 1.0f;
    static constexpr float BaseFadeOpacity = 0.3f;

    // 부쉬를 완전 초기화 할지
    bool bNeedsRefresh = false;
    // 이전 프레임에 겹친 상태였는지
    bool bHadOverlap = false;

    void RecalculateOpacities();

private:
    // 완전 오버랩 여부 검사
    bool IsCapsuleFullyInside(AWTCharacterBase* Char) const;
    // 입장·퇴장 처리
    void ApplyEnter(AWTCharacterBase* Char);
    void ApplyExit(AWTCharacterBase* Char);
    // 주기적 검사
    void ManageProcessedCharacters();

public:
    // 공격 시 3×3 영역을 1초간 적에게 리빌하고, 같은 영역 내 아군도 함께 리빌 후 재숨김
    void RevealForAttack(class AWTCharacterBase* Attacker, float Duration);

private:
    // Reveal 중 덮어쓴 셀들의 원래 opacity 저장
    TMap<int32, float> SavedOpacities;

    bool bIsRevealing = false; // 내부에서 사용할 Reveal 플래그

    // RevealTimer용 핸들
    FTimerHandle RevealTimerHandle;

private:
    TArray<float> InstanceTargets;

    UPROPERTY(EditAnywhere, Category = "BushCluster|Fade")
    float FadeSpeed = 6.f; // 초당 보간 속도
};
