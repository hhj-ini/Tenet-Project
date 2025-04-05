

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Actor/WTRewindState.h"
#include "WTRewindComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class WTIIN_API UWTRewindComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UWTRewindComponent();

    // 매 프레임 호출되는 함수
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    // 리와인드 시작 함수 (TargetState는 기존 호출 인터페이스와의 호환을 위해 전달되지만, 내부에서는 사용하지 않습니다)
    UFUNCTION(BlueprintCallable, Category = "Rewind")
    void StartRewind(const FWTRewindState& TargetState, float Duration);

    // 스냅샷 저장 함수
    UFUNCTION(BlueprintCallable, Category = "Rewind")
    void CaptureSnapshot();

    // 지정된 QueryTime과 가장 근접한 스냅샷을 반환합니다.
    UFUNCTION(BlueprintCallable, Category = "Rewind")
    FWTRewindState GetSnapshotAtTime(float QueryTime) const;

    // 현재 리와인드 진행 여부
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rewind")
    bool bIsRewinding;

    // 시전자 모드 설정 함수
    void SetForceZeroEnergy(bool bForce);

protected:
    virtual void BeginPlay() override;

private:
    // 리와인드 진행 시간 관련 변수
    float RewindDuration;
    float RewindElapsedTime;

    // 스냅샷 캡처 관련 변수
    float TimeSinceLastSnapshot; // 마지막 스냅샷 이후 경과 시간
    float SnapshotInterval;      // 스냅샷 캡처 간격 (예: 0.1초)

    // 입력 제어를 위한 소유자 컨트롤러 캐시
    APlayerController* OwnerPC;

    // 입력 비활성화/재활성화 함수
    void DisableOwnerInput();
    void EnableOwnerInput();

    // 3초 분량의 스냅샷 배열
    UPROPERTY()
    TArray<FWTRewindState> Snapshots;

    // 시전자 모드 여부 (Energy를 강제로 0으로 유지할지 여부)
    bool bForceZeroEnergy;
};
