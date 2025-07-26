#pragma once

#include "CoreMinimal.h"
#include "GeometryCollection/GeometryCollectionActor.h"
#include "Interface/WTInteractableByAttack.h"
#include "WTBreakableBlockActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetActorDestroyedSignature, AActor*, DestroyedActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetActorRestoredSignature, AActor*, RestoredActor);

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
	Unbroken UMETA(DisplayName = "Unbroken"),			// 파괴되지 않음
	PendingBreak UMETA(DisplayName = "PendingBreak"),	// 파괴 대기중
	Breaking UMETA(DisplayName = "Breaking"),			// 파괴중
	Broken UMETA(DisplayName = "Broken"),				// 파괴됨
	Restoring UMETA(DisplayName = "Restoring"),			// 복원중
	Finished UMETA(DisplayName = "Finished")			// Destroy 대기중
};


UCLASS()
class WTIIN_API AWTBreakableBlockActor : public AGeometryCollectionActor, public IWTInteractableByAttack
{
	GENERATED_BODY()

public:
	AWTBreakableBlockActor();
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	static TSet<TWeakObjectPtr<AWTBreakableBlockActor>> InvalidActors;

	bool IsBroken();
	void SetFrozenStatus(bool IsFrozen);
	void SetSpeedStatus(bool IsSpeedChanged);
	void SetDescentTeam(bool Team);
	void SetHitLocation(const FVector& InLocation) { HitLocation = InLocation; }

	virtual UClass* GetInteractableActorType() override { return AWTBreakableBlockActor::StaticClass(); }

public:
	UPROPERTY()
	FOnTargetActorDestroyedSignature OnTargetActorDestroyed;

	UPROPERTY()
	FOnTargetActorRestoredSignature OnTargetActorRestored;

	UChildActorComponent* Indicator;

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	// Geometry Collection Asset : 분할된 메시 데이터 자산
	UGeometryCollection* GeometryAsset;

	UMaterialInterface* DamagedMaterial0;
	UMaterialInterface* DamagedMaterial1;
	UMaterialInterface* DamagedMaterial2;

	// 파괴 직후 조각들을 캡처한 정보
	TArray<FFragmentRestoreData> InitialStates;

	// Block 감지용 Collision Component
	UPROPERTY()
	class UBoxComponent* BlockBox;

	// Overlap 감지용 Collision Component
	UPROPERTY()
	class UBoxComponent* OverlapBox;

	UPROPERTY()
	class UBoxComponent* DamageVolume;

	// 타이머 핸들
	FTimerHandle DestroyTimerHandle;
	FTimerHandle RestoreTimerHandle;
	FTimerHandle DisableTimerHandle;
	FTimerHandle DamageTimerHandle;

	TArray<class AWTCharacterBase*> OverlappingPlayers;

	// 상태 관리 용도
	EBlockStatus Status = EBlockStatus::Unbroken;

	// 데미지
	float FragmentDamage = 170.f;
	
	// 복원 진행된 시간
	float RestoreElapsedTime = 0.f;

	// 복원 애니메이션 재생 시간
	float RestoreDuration = 1.f;

	// 시작한 시간 (시작 직후 충돌 무시를 위해)
	float BeginTime = 0.f;

	// 타격된 횟수
	UPROPERTY(ReplicatedUsing = OnRep_HitCount)
	uint8 HitCount;

	UFUNCTION()
	void OnRep_HitCount();
	uint8 DamageCount = 0;

	// 파괴한 팀
	uint8 bDestroyedTeamFlag : 1;

	// Descent 스킬이 적용되어 있는지
	uint8 bDescentSkill : 1;
	// 적용되어있다면 팀이 어디인지
	uint8 bDescentTeam : 1;

	// 타비 스킬 적용되었는지
	uint8 bIsFrozen : 1;

	// 파괴 직후 Transform 캡처
	void CapturePreBreakStates();

	// 파괴가 완료되고 조각이 멈춘 후 Transform 캡처
	void CapturePostBreakStates();

	// 파괴를 위해 Field 소환
	void DestroyActor();

	// 복원 시작
	void StartRestore();

	// 복원 업데이트 (Tick마다 호출)
	void UpdateRestore(float DeltaTime);

	// 조각을 복원에 알맞은 상태로 준비
	void PrepareRestoreHandles();

	void DestroyGeometry();

	void SpawnNewActor();

	void DisableGeometry();
	void ActiveGeometry();

	void ChangeMaterial();

	void ReserveDestroy();

	void ChangeStatusBroken();

	void CompleteRestore();

// Damage Section
private:
	void CreateOverlapVolume();
	void GetOverlappingPlayers();
	void ApplyDamageToPlayer();

	// 근접공격 감지용
	float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	// 포탈이 있다면 파괴
	void DestroyPortal();

	// 유효하지 않은 인스턴스인지 확인
	bool IsActorInvalid();

	// 끼인 캐릭터 내보내기
	void PushCharacterOut();

	// 안전한 위치 찾기
	bool FindSafeTeleportLocation(ACharacter* Character, FVector& OutLocation);

	UFUNCTION()
	void OnBlockBoxHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	void OnOverlapBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnGeometryCollectionHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	// Geometry Collection이 파괴되었을 때 한 번 호출되는 이벤트
	UFUNCTION()
	void OnBroken(const FChaosBreakEvent& BreakEvent);

	// 타격 위치
	UPROPERTY(Replicated)
	FVector_NetQuantize HitLocation;
	FVector_NetQuantize NormalImpulseVector;

private:
	// 데미지 가하는 대상 처리하기 위한 플레이어 컨트롤러
	AController* LastAttacker;
};
