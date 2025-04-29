// WtBreakableBlockActor.h

#pragma once

#include "CoreMinimal.h"
#include "GeometryCollection/GeometryCollectionActor.h"
#include "WtBreakableBlockActor.generated.h"

class UGeometryCollection;

USTRUCT()
struct FFragmentRestoreData
{
    GENERATED_BODY()

    int32 ParticleUniqueIdx = INDEX_NONE; // 고유 ID
    FVector StartPosition;
    FQuat StartRotation;
    FVector TargetPosition;
    FQuat TargetRotation;
};

UCLASS()
class WTIIN_API AWTBreakableBlockActor : public AGeometryCollectionActor
{
    GENERATED_BODY()

public:
    AWTBreakableBlockActor();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

private:
    UGeometryCollection* GeometryAsset = nullptr;

    TMap<int32, FFragmentRestoreData> RestoreStateMap;

    bool bIsDestroyed = false;
    bool bIsRestoring = false;
    float RestoreElapsedTime = 0.f;
    float RestoreDuration = 2.f;
    float BeginTime = 0.f;

    void CapturePreBreakStates();
    void CapturePostBreakStates();
    void DestroyActor();
    void StartRestore();
    void UpdateRestore(float DeltaTime);

    UFUNCTION()
    void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
