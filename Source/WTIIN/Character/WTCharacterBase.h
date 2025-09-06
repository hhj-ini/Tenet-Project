 // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/WTAnimationAttackInterface.h"
#include "Interface/WTAnimationSkillInterface.h"
#include "Interface/WTCharacterWidgetInterface.h"
#include "Interface/WTRewindableInterface.h"
#include "Components/CapsuleComponent.h"
#include "UI/OverlayBarWidget.h"
#include "Components/SphereComponent.h"
#include "ActorIndicator/FootIndicatorComponent.h"
#include "ActorIndicator/LookDirectionIndicatorComponent.h"
#include "ActorIndicator/WTAttackIndicator.h"
#include "GameData/WTCharacterBaseStat.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "ActorProjectile/WTProjectile.h"
#include "WTEnum.h"

#include "WTCharacterBase.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnSkillCooldownStartedDelegate, float /*TotalCooldown*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnSkillCooldownUpdatedDelegate, float /*RemainingTime*/);
DECLARE_MULTICAST_DELEGATE(FOnSkillCooldownFinishedDelegate);

UCLASS()
class WTIIN_API AWTCharacterBase : public ACharacter, public IWTAnimationAttackInterface, public IWTAnimationSkillInterface, 
	public IWTCharacterWidgetInterface, public IWTRewindableInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWTCharacterBase();

	virtual void Tick(float DeltaTime) override;
	virtual void BeginPlay() override;
	virtual void PostInitializeComponents() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual void Destroyed() override;

	// 콜리전 프리셋 팀별 등록 함수
	void SetTeamCollisionPreset();

	FOnSkillCooldownStartedDelegate OnSkillCooldownStarted;
	FOnSkillCooldownUpdatedDelegate OnSkillCooldownUpdated;
	FOnSkillCooldownFinishedDelegate OnSkillCooldownFinished;

	virtual void Skill();

	bool bUseSkillAttackIndicator = false;   // 스킬 드래그 시 AttackIndicator 사용 여부
	bool UseSkillAttackIndicator() const { return bUseSkillAttackIndicator; }

	// 컨트롤러에서 드래그한 위치를 전달
	bool IsUsingSkillIndicator() { return bUseSkillIndicator; }

	float GetSkillRadius() { return SkillRangeRadius; }
	float GetSkillRange() { return SkillRange; }

	// 스킬 버튼 드래그 방식 사용
	bool IsUsingSkillJoystick() { return bUseSkillJoystick; }
	
	// 포탈 인디케이터 사용
	bool IsUsingPortalIndicator() { return bUsePortalIndicator; }

	// 넉백중인지 전달
	bool IsKnockback() { return bIsKnockback; }
	void SetKnockback(bool Status) { bIsKnockback = Status; }
	void ResetKnockbackFlag() { bIsKnockback = false; }

	// 팀 관련 변수
	uint8 GetTeam();
	uint8 GetLocalPlayerTeam() const;

	// 외곽선 변수
	UFUNCTION(BlueprintCallable)
	void SetOutlineEnabled(bool bEnable);

protected:
	virtual void SetCharacterControlData(const class UWTCharacterControlData* CharacterControlData);

	// 리플리케이션 등록 함수
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(EditAnywhere, Category = CharacterControl, Meta = (AllowPrivateAccess = "true"))
	TMap<ECharacterControlType, class UWTCharacterControlData*> CharacterControlManager;

// Attack Data Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
	TObjectPtr<class UAnimMontage> AttackMontage;

// Attack Hit Section
protected:
	virtual float GetMeleeAttackExtraForwardOffset() const { return 50.f; }
	virtual float GetMeleeAttackBoxCenterOffset() const { return Stat->GetTotalStat().AttackRange * 0.5f; }
	virtual FVector GetMeleeAttackBoxHalfExtent() const { return FVector(50.f, 50.f, 50.f); }

	virtual void AttackHitCheck() override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	FTimerHandle ActionAnimTimerHandle;

	bool bPendingRestoreMovement = false; // 공격이 이동 복구를 시도했지만, 스킬 락 때문에 밀린 경우

// Rnaged Attack Section
protected:
	virtual void ProjectileAttack();

	virtual FVector GetProjectileSpawnLocation() const;

	virtual void ConfigureProjectile(AWTProjectile* Projectile);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	TObjectPtr<USceneComponent> ProjectileSpawnPoint;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<AActor> ProjectileClass;

	bool bCanRangedAttack = true;
	FTimerHandle RangedAttackCooldownHandle;

	void ResetRangedAttack();

	void SpawnProjectile(AWTCharacterBase* CharacterToPlay);

// Skill Section
protected:
	// 스킬 영역 관련 파라미터 (반지름, 지속시간, 효과 타입)
	// 기본 영역 반지름 400 (즉, 지름 8m), 지속시간 6초, 효과 타입 "Freeze"
	virtual float GetSkillAreaRadius() const { return 400.f; }
	virtual float GetSkillAreaLifeTime() const { return 6.f; }
	virtual FName GetSkillAreaEffectType() const { return FName("Freeze"); }

	// 스킬 효과 실행: 영역 액터를 생성하여 해당 영역에 효과를 부여합니다.
	virtual void ExecuteSkill();

	// 애님 노티파이 함수
	virtual void SkillHitCheck() override;

	// 스킬 애니메이션 재생 함수
	void PlaySkillAnimation(AWTCharacterBase* CharacterToPlay);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
	TObjectPtr<class UAnimMontage> SkillActionMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	float SkillRangeRadius = 300.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	float SkillRange = 0.f;

	// 스킬 애니메이션 종료 후 호출되는 함수 (공통 로직)	
	virtual void SkillActionEnd(UAnimMontage* Montage, bool bInterrupted);	

	// 스킬 캐스팅 상태 플래그
	bool bIsSkillCasting = false;

	// 에너지 소모 관련 함수 (필요시)
	float ConsumeSkillEnergy(float EnergyCost);
	FTimerHandle SkillDestroyTimerHandle;

	// 스킬 호출 직전 저장한 원래 회전값
	FRotator CachedOriginalRotation;

	// 스킬 버튼 드래그로부터 설정된 목표 위치
	FVector SkillTargetLocation;

	// 스킬 애님 노티파이 시간: 상속받은 클래스에서 값을 변경할 수 있도록 BlueprintReadOnly 속성 추가
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	float SkillAnimNotifyTime;

	float SkillPlayRate = 1.0f; // 스킬 몽타주 재생 속도

	bool bUseSkillIndicator = false;	// 스킬 인디케이터 사용여부			디센트, 매드
	bool bUseSkillJoystick = false;		// 스킬 드래그 방식 사용여부		디센트, 매드, 포스, 리코, 슬리 
	bool bUsePortalIndicator = false;	// 스킬 포탈 인디케이터 사용여부	포스

	uint8 bIsKnockback : 1;

// Skill Cooldown 관련 멤버 및 함수
public:
	// 추가: HUD의 Cooldown 위젯 인스턴스를 저장할 포인터 및 설정 함수
	UPROPERTY(BlueprintReadOnly, Category = "Skill")
	class UWTSkillCooldownWidget* SkillCooldownWidgetInstance;

	UFUNCTION(BlueprintCallable, Category = "Skill")
	void SetSkillCooldownWidget(class UWTSkillCooldownWidget* InCooldownWidget);

protected:
	void ApplySkillCooldown(float CooldownTime);
	void StartSkillCooldown();
	void UpdateSkillCooldownWidget();
	void OnSkillCooldownComplete();

	FTimerHandle SkillCooldownHandle;

	bool bIsSkillOnCooldown = false;
	float SkillCooldownStartTime;
	FTimerHandle SkillCooldownUpdateTimerHandle;

// Default Attack Section
protected:
	virtual void Attack();
	void AttackHitConfirm(AActor* HitActor, FHitResult const& HitResult);
 
// Attack Button Indicator Section
public:
	bool UseTargetIndicator() const { return bUseTargetIndicator; }
	float GetTargetIndicatorRange() const { return TargetIndicatorRange; }

protected:
	bool bUseTargetIndicator = false;
	float TargetIndicatorRange = 0.0f;

// Teleport Section
public:
	UFUNCTION(BlueprintCallable, Category = "Teleport")
	virtual void TeleportThroughPortal(class AWTForcePortal* EnteredPortal);
	virtual void ResetTeleport();

protected:
	// 텔레포트 중복 실행 방지용 변수 (모든 캐릭터가 공통으로 사용)
	bool bCanTeleport = true;

// Dead Section
public:
	virtual void SetDead();

	UFUNCTION()
	virtual void OnRespawnTimeExpired();

	// Sig 스킬에 의한 즉시 부활 함수 (Sig 스킬에서 호출)
	UFUNCTION(BlueprintCallable, Category = "Respawn")
	virtual void InstantRespawn();

protected:
	// 몽타주 관련 멤버 변수
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Stat, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UAnimMontage> DeadMontage;

	void PlayDeadAnimation();

	// 부활 관련 멤버 변수
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Respawn")
	FVector SavedDeadLocation;

	// 죽음 애니메이션 종료 타이머 핸들 (부활 시 취소하기 위해 멤버 변수로 선언)
	FTimerHandle DeadAnimEndHandle;

	// 즉시 부활 처리되었는지 여부 플래그
	bool bInstantResurrected = false;
	
	float RespawnTime = 10.0f;

// Invincible Section
protected:
	// 무적 상태 플래그
	bool bIsInvincible = false;

	// 무적 상태를 표시할 구 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Invincibility", meta = (HideInEditor))
	TObjectPtr<UStaticMeshComponent> InvincibilitySphere;

	// 무적 타이머 핸들
	FTimerHandle InvincibilityTimerHandle;

	// 무적 상태 활성화/비활성화 함수
	void EnableInvincibility();
	void DisableInvincibility();

// Stat Section
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Character")
	FName SelectedCharacter;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Stat, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UWTCharacterStatComponent> Stat;

protected:
	void ApplyStat(const FWTCharacterBaseStat& BaseStat, const FWTCharacterBaseStat& ModifierStat);

// Rewind Section
public:
	// IWTRewindableInterface 구현
	virtual void SaveRewindState_Implementation(const FWTRewindState& NewState) override {} // 필요시 구현
	virtual void RewindToState_Implementation(const FWTRewindState& RewindState) override;

	void RewindMontageEnded(UAnimMontage* Montage, bool bInterrupted);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
	TObjectPtr<class UAnimMontage> RewindMontage;

	// 기존 멤버들 외에 리와인드 컴포넌트 추가
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rewind")
	class UWTRewindComponent* RewindComponent;

	FTimerHandle DisableControllerTimerHandle;

// Hit Effect Section
private:
	UMaterialInstanceDynamic* CharColorMat;

	FTimerHandle ColorRestoreTimerHandle;

	UFUNCTION()
	void RestoreCharColor();

public:
	void FlashCharRed();

// UI Widget Section
public:
	/** OverlayBarWidget 포인터를 안전하게 꺼내거나, 바로 숨김/표시할 수 있는 함수 */
	UOverlayBarWidget* GetOverlayBarWidget() const { return OverlayBar; }
	void SetOverlayBarVisibility(ESlateVisibility InVisibility)
	{
		if (OverlayBar)
			OverlayBar->SetVisibility(InVisibility);
	}

	void SetOverlayBarNickName(FString InNameString);

	protected:
		// OverlayBar가 이미 한 번 켜졌는지 체크
		bool bOverlayShown = false;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	TObjectPtr<class UWidgetComponent> OverlayWidgetComponent;

	// 블루프린트에서 세팅할 OverlayBar 클래스 레퍼런스
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UOverlayBarWidget> OverlayBarClass;

	// 생성된 OverlayBar 인스턴스
	UPROPERTY()
	UOverlayBarWidget* OverlayBar;

	virtual void SetupCharacterWidget(class UWTUserWidget* InUserWidget) override;

// Controller Setting Section
private:
	void DisableController();

// Indicator Component Section
public:
	UPROPERTY(EditDefaultsOnly, Category = "Indicator|Attack")
	FWTIndicatorSpec AttackIndicatorSpec;

	UPROPERTY(EditDefaultsOnly, Category = "Indicator|Skill")
	FWTIndicatorSpec SkillIndicatorSpec;

	const FWTIndicatorSpec& GetIndicatorSpec(EWTIndicatorPurpose Purpose) const
	{
		return (Purpose == EWTIndicatorPurpose::Attack) ? AttackIndicatorSpec : SkillIndicatorSpec;
	}

	/** 인디케이터가 캐릭터 앞에서 얼마나 떨어진 지점부터 시작할지 (cm) */
	virtual float GetAttackIndicatorStartOffset() const
	{
		// 원거리 캐릭터 시작 위치를 디폴트로 설정
		float HorizontalDist = FVector::Dist2D(GetProjectileSpawnLocation(), GetActorLocation());
		return HorizontalDist;
	}

public:
	UFUNCTION()
	void UpdateIndicatorColors();

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Indicator")
	UFootIndicatorComponent* FootIndicator;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Indicator")
	ULookDirectionIndicatorComponent* LookIndicator;

// Slow Debuff manage Section
public:
	FTimerHandle SlowTimerHandle;

// Material Section
private:
	UPROPERTY()
	UMaterialInstanceDynamic* OpacityMat;

public:
	void InitializeOpacityMaterial()
	{
		// 슬롯 인덱스 0에만 적용
		OpacityMat = GetMesh()->CreateDynamicMaterialInstance(0);
	}

	void SetCharOpacity(float InOpacity)
	{
		if (OpacityMat)
			OpacityMat->SetScalarParameterValue(TEXT("CharOpacity"), InOpacity);
	}

// Movement Section
private:
		/** 이동 복원을 막고 있는지 여부 */
		UPROPERTY(VisibleAnywhere)
		bool bMovementLocked = false;

public:
	/** 얼림 등으로 이동을 잠글 때 호출 */
	void LockMovement();

	/** 얼림 효과가 끝나면 호출 */
	void UnlockMovement();

// Button Logic Section
public:
	UFUNCTION(BlueprintPure)
	bool CanCastSkillNow() const;

	// 현재 상태(bCanAttack && !bForceAttackUIDisabled)를 기준으로 로컬 공격 버튼을 재계산
	void RefreshAttackUIButton();

	// 외부 사유 on/off (설정 시 즉시 재계산)
	void SetForceAttackUIDisabled(bool bNew);

private:
	UPROPERTY(VisibleAnywhere)
	bool bForceAttackUIDisabled = false;

//========================================================================================================================
// Replecation Section
//========================================================================================================================

protected:
	UFUNCTION(Client, Unreliable)
	void ClientRPCPlaySkillAnimation(AWTCharacterBase* CharacterToPlay);

	UFUNCTION(Client, Reliable)
	void ClientRPCPlaySkillUseIndicator(AWTCharacterBase* CharacterToPlay, FVector_NetQuantize SkillSpawnLocation);

	UFUNCTION(Client, Unreliable)
	void ClientRPCPlayAttackAnimation(AWTCharacterBase* CharacterToPlay);

	UFUNCTION(Client, Unreliable)
	void ClientRPCDead(AWTCharacterBase* DeadCharacter);

	// 쿨타임 계산은 클라이언트에서 하도록 로직 변경
	UFUNCTION(Client, Reliable)
	void ClientRPCCooldown(float CooldownTime);

	UFUNCTION(Server, Reliable)
	void ServerRPCAttackHit(const FHitResult& HitResult, float HitCheckTime);

	UFUNCTION(Server, Reliable)
	void ServerRPCSpawnProjectile(AWTCharacterBase* CharacterToPlay);

	UFUNCTION(Server, Reliable, WithValidation)
	void ServerRPCSkill(float SkillClientTime);

	UFUNCTION(Client, Reliable)
	void ClientRPCRespawn(AWTCharacterBase* RespawnCharacter);

	UFUNCTION(Client, Reliable)
	void ClientRPCRewind(AWTCharacterBase* CharacterToPlay);

public:
	UFUNCTION(Client, Reliable)
	void ClientRPCSleyAttackEffect();

// Skill Replecation Section
protected:
	UPROPERTY(Replicated)
	uint8 bCanSkill : 1;

	// 디폴트 스킬 애니메이션 시간, 생성자에서 GetPlayLength로 넘겨줌
	float SkillTime = 0.0f;

// Attack Replecation Section
public:
	bool CanAttack() const { return bCanAttack; }
protected:
	// 공격 가능 변수
	UPROPERTY()
	uint8 bCanAttack : 1;

// Skill Validation Section
private:
	float LastSkillTime = 0.0f;

	bool VerifySkill(float SkillClientTime);

// End Play
public:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	class AWTPlayerGrave* PlayerGrave;
	void CleanUpResources();

// Sound Section
protected:
	UPROPERTY()
	USoundBase* AttackSound;

	UPROPERTY()
	USoundBase* SkillSound;

	void PlayAttackSound();
	void PlaySkillSound();
};
