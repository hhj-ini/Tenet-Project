#pragma once

#include "CoreMinimal.h"
#include "GeometryCollection/GeometryCollectionActor.h"
#include "Interface/WTInteractableByAttack.h"
#include "WTBreakableBlockActor.generated.h"

// 튜토리얼을 위한 델리게이트
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetActorDestroyedSignature, AActor*, DestroyedActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetActorRestoredSignature, AActor*, RestoredActor);

class UGeometryCollection;

// 조각의 위치정보를 저장하는 구조체
USTRUCT()
struct FFragmentRestoreData
{
	GENERATED_BODY()

	FVector StartPosition;
	FQuat StartRotation;

	FVector TargetPosition;
	FQuat TargetRotation;
};

// 조각의 파괴 상태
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

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
// Indicator Section
	UChildActorComponent* Indicator;

private:
// Status Section
	// GC의 파괴 상태
	UPROPERTY(VisibleAnywhere)
	EBlockStatus Status = EBlockStatus::Unbroken;

	// 파괴한 팀
	uint8 bDestroyedTeamFlag : 1;

	// Descent 스킬이 적용되어 있는지
	uint8 bDescentSkill : 1;

	// 적용되어있다면 팀이 어디인지
	uint8 bDescentTeam : 1;

	// 타비 스킬 적용되었는지
	uint8 bIsFrozen : 1;

	void DisableGeometry();
	void ActiveGeometry();
	void ChangeStatusBroken();

public:
	bool IsBroken();
	void SetFrozenStatus(bool IsFrozen);
	void SetSpeedStatus(bool IsSpeedChanged);
	void SetDescentTeam(bool Team);


private:
// Destroy Section
	// 타격된 횟수
	UPROPERTY(ReplicatedUsing = OnRep_HitCount)
	uint8 HitCount;

	// 파괴를 위해 Field 소환
	void DestroyActor();

	// 파괴 카운트 누적 처리
	UFUNCTION()
	void OnRep_HitCount();
	uint8 DamageCount = 0;

	// 타격 위치
	UPROPERTY(Replicated)
	FVector_NetQuantize HitLocation;
	FVector_NetQuantize NormalImpulseVector;

	void ReserveDestroy();

public:
	void SetHitLocation(const FVector& InLocation) { HitLocation = InLocation; }

private:
// Restore Section
	// 파괴 직후 조각들을 캡처한 정보
	TArray<FFragmentRestoreData> InitialStates;

	// 복원 진행된 시간
	float RestoreElapsedTime = 0.f;

	// 복원 애니메이션 재생 시간
	float RestoreDuration = 1.f;

	// 복원 시작
	void StartRestore();

	// 복원 업데이트 (Tick마다 호출)
	void UpdateRestore(float DeltaTime);

	// 조각을 복원에 알맞은 상태로 준비
	void PrepareRestoreHandles();

	// 파괴 직후 Transform 캡처
	void CapturePreBreakStates();

	// 파괴가 완료되고 조각이 멈춘 후 Transform 캡처
	void CapturePostBreakStates();

	void CompleteRestore();

	void DestroyGeometry();

	// 복원 완료 이후 새로운 Actor Spawn
	void SpawnNewActor();

	// 포탈이 있다면 파괴
	void DestroyPortal();

	// 안전한 위치 찾기
	bool FindSafeTeleportLocation(ACharacter* Character, FVector& OutLocation);

	// 끼인 캐릭터 내보내기
	void PushCharacterOut();


private:
// Collision Section
	// Block 감지용 Box Collision
	UPROPERTY()
	class UBoxComponent* BlockBox;

	// Overlap 감지용 Box Collision
	UPROPERTY()
	class UBoxComponent* OverlapBox;

	// 데미지를 주는 영역
	UPROPERTY()
	class UBoxComponent* DamageVolume;


private:
// Timer Section
	FTimerHandle DestroyTimerHandle;
	FTimerHandle RestoreTimerHandle;
	FTimerHandle DisableTimerHandle;
	FTimerHandle DamageTimerHandle;
	FTimerHandle 

private:
// Asset Section
	// Geometry Collection Asset : 분할된 메시 데이터 자산
	UGeometryCollection* GeometryAsset;

	// 머티리얼
	UMaterialInterface* DamagedMaterial0;
	UMaterialInterface* DamagedMaterial1;
	UMaterialInterface* DamagedMaterial2;

	void ChangeMaterial();


private:
// Damage Section
	// 조각의 데미지
	float FragmentDamage = 170.f;

	// Damage Volume 안에 있는 Player
	TArray<class AWTCharacterBase*> OverlappingPlayers;

	// 근접공격 감지용
	float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	void CreateOverlapVolume();
	void GetOverlappingPlayers();
	void ApplyDamageToPlayer();

	// 데미지 가하는 대상 처리하기 위한 플레이어 컨트롤러
	AController* LastAttacker;

private:
// Physics Section
	UFUNCTION()
	void OnBlockBoxHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	UFUNCTION()
	void OnOverlapBoxOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	// Geometry Collection이 파괴되었을 때 한 번 호출되는 이벤트
	UFUNCTION()
	void OnBroken(const FChaosBreakEvent& BreakEvent);

	// 시작한 시간 (시작 직후 충돌 무시를 위해)
	float BeginTime = 0.f;


public:
// Server Section
	static TSet<TWeakObjectPtr<AWTBreakableBlockActor>> InvalidActors;

	// 유효하지 않은 인스턴스인지 확인
	bool IsActorInvalid();


public:
// Delegate Section (For Tutorial)
	UPROPERTY()
	FOnTargetActorDestroyedSignature OnTargetActorDestroyed;

	UPROPERTY()
	FOnTargetActorRestoredSignature OnTargetActorRestored;

public:
// Interface Section
	virtual UClass* GetInteractableActorType() override { return AWTBreakableBlockActor::StaticClass(); }

};
