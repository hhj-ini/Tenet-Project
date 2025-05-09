#pragma once

#include "CoreMinimal.h"
#include "GeometryCollection/GeometryCollectionActor.h"
#include "WTBreakableBlockActor.generated.h"

class UGeometryCollection;

USTRUCT()
struct FFragmentRestoreData
{
	GENERATED_BODY()

	FVector StartPosition;
	FQuat StartRotation;

	FVector TargetPosition;
	FQuat TargetRotation;
};

UENUM(BlueprintType)
enum class EBlockStatus : uint8
{
	Unbroken UMETA(DisplayName = "Unbroken"),
	PendingBreak UMETA(DisplayName = "PendingBreak"),
	Broken UMETA(DisplayName = "Broken"),
	Restoring UMETA(DisplayName = "Restoring"),
	Finished UMETA(DisplayName = "Finished")
};


UCLASS()
class WTIIN_API AWTBreakableBlockActor : public AGeometryCollectionActor
{
	GENERATED_BODY()

public:
	AWTBreakableBlockActor();

	static TSet<TWeakObjectPtr<AWTBreakableBlockActor>> InvalidActors;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	UGeometryCollection* GeometryAsset;

	TArray<FFragmentRestoreData> InitialStates;

	FTimerHandle DestroyTimerHandle;
	FTimerHandle RestoreTimerHandle;

	EBlockStatus Status = EBlockStatus::Unbroken;

	float FragmentDamage = 170.f;
	float LastHitTime = -1000.0f; 
	float HitDebounceDuration = 0.2f;
	float RestoreElapsedTime = 0.f;
	float RestoreDuration = 1.f;
	float BeginTime = 0.f;
	int32 HitCount = 0;

	void CapturePreBreakStates();
	void CapturePostBreakStates();
	void DestroyActor();
	void StartRestore();
	void UpdateRestore(float DeltaTime);
	void PrepareRestoreHandles();
	bool IsActorInvalid();

	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnBroken(const FChaosBreakEvent& BreakEvent);

	FVector HitLocation;
};
