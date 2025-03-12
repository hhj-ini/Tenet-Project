// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interface/WTAnimationAttackInterface.h"
#include "Interface/WTAnimationSkillInterface.h"
#include "Interface/WTCharacterWidgetInterface.h"
#include "Components/SphereComponent.h"
#include "GameData/WTCharacterBaseStat.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "ActorProjectile/WTProjectile.h"

#include "WTCharacterBase.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnSkillCooldownStartedDelegate, float /*TotalCooldown*/);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnSkillCooldownUpdatedDelegate, float /*RemainingTime*/);
DECLARE_MULTICAST_DELEGATE(FOnSkillCooldownFinishedDelegate);

UENUM()
enum class ECharacterControlType : uint8
{
	Shoulder,
	Top
};

UCLASS()
class WTIIN_API AWTCharacterBase : public ACharacter, public IWTAnimationAttackInterface, public IWTAnimationSkillInterface, public IWTCharacterWidgetInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWTCharacterBase();

	virtual void PostInitializeComponents() override;

	FOnSkillCooldownStartedDelegate OnSkillCooldownStarted;
	FOnSkillCooldownUpdatedDelegate  OnSkillCooldownUpdated;
	FOnSkillCooldownFinishedDelegate OnSkillCooldownFinished;

	virtual void Skill();

protected:
	virtual void SetCharacterControlData(const class UWTCharacterControlData* CharacterControlData);

	// 리플리케이션 등록 함수
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UPROPERTY(EditAnywhere, Category = CharacterControl, Meta = (AllowPrivateAccess = "true"))
	TMap<ECharacterControlType, class UWTCharacterControlData*> CharacterControlManager;

// Attack Data Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Attack, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UWTComboActionData> ComboActionData;

// Default Attack Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
	TObjectPtr<class UAnimMontage> AttackMontage;

	virtual void Attack();

	void AttackHitConfirm(AActor* HitActor);

	virtual void AttackHitCheck() override;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

// Melee Attack Section
protected:

	virtual float GetMeleeAttackExtraForwardOffset() const { return 50.f; }
	virtual float GetMeleeAttackBoxCenterOffset() const { return Stat->GetTotalStat().AttackRange * 0.5f; }
	virtual FVector GetMeleeAttackBoxHalfExtent() const { return FVector(50.f, 50.f, 50.f); }

// Rnaged Attack Section
protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile")
	TObjectPtr<USceneComponent> ProjectileSpawnPoint;

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<AActor> ProjectileClass;

	virtual void ProjectileAttack();

	void ResetRangedAttack();
	void SpawnProjectile(AWTCharacterBase* CharacterToPlay);

	virtual FVector GetProjectileSpawnLocation() const;
	virtual void ConfigureProjectile(AWTProjectile* Projectile);

	bool bCanRangedAttack = true;
	FTimerHandle RangedAttackCooldownHandle;

// Skill Section
protected:

	virtual float GetSkillAreaRadius() const { return 400.f; } // 반지름 4m = 지름 8m
	virtual float GetSkillAreaLifeTime() const { return 6.f; } // 지속시간
	virtual FName GetSkillAreaEffectType() const { return FName("Freeze"); } // 효과타입

	// 스킬 효과 실행: 영역 액터를 생성하여 해당 영역에 효과를 부여합니다.
	virtual void ExecuteSkill();

	// 애님 노티파이 함수
	virtual void SkillHitCheck() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Animation)
	TObjectPtr<class UAnimMontage> SkillActionMontage;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	float SkillAnimNotifyTime;

	float SkillPlayRate = 1.0f; // 스킬 몽타주 재생 속도

	// 스킬 애니메이션 종료 후 호출되는 함수 (공통 로직)	
	void SkillActionEnd(UAnimMontage* Montage, bool bInterrupted);	

	// 스킬 캐스팅 상태 플래그
	bool bIsSkillCasting = false;

	// 에너지 소모 관련 함수 (필요시)
	float ConsumeSkillEnergy(float EnergyCost);
	FTimerHandle SkillDestroyTimerHandle;

// Skill Cooldown Section
protected:

	void ApplySkillCooldown(float CooldownTime);
	virtual void StartSkillCooldown();
	void UpdateSkillCooldownWidget();
	void OnSkillCooldownComplete();

	FTimerHandle SkillCooldownHandle;

	bool bIsSkillOnCooldown = false;

	float SkillCooldownTotal;
	float SkillCooldownStartTime;
	FTimerHandle SkillCooldownUpdateTimerHandle;
 
// Dead Section
protected:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Stat, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UAnimMontage> DeadMontage;

	virtual void SetDead();
	void PlayDeadAnimation();

	float DeadEventDelayTime = 5.0f;

// Stat Section
protected:

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Character")
	FName SelectedCharacter;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Stat, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UWTCharacterStatComponent> Stat;

	void ApplyStat(const FWTCharacterBaseStat& BaseStat, const FWTCharacterBaseStat& ModifierStat);

// UI Widget Section
protected:

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI") 
	USceneComponent* WidgetContainer;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Widget, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UWidgetComponent> HpBar;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Widget, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UWidgetComponent> EnergyBar;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Widget, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UWidgetComponent> Cooldown;

	virtual void SetupCharacterWidget(class UWTUserWidget* InUserWidget) override;

public:

	FORCEINLINE UWidgetComponent* GetHpBar()
	{
		return HpBar;
	};

	FORCEINLINE UWidgetComponent* GetEnergyBar()
	{
		return EnergyBar;
	}

// Replecation Section
protected:

	UFUNCTION(Client, Unreliable)
	void ClientRPCPlaySkillAnimation(AWTCharacterBase* CharacterToPlay);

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
	void ServerRPCAttackMiss();


// Skill Replecation Section
protected:

	UPROPERTY(ReplicatedUsing = OnRep_CanSkill)
	uint8 bCanSkill : 1;

	UFUNCTION()
	void OnRep_CanSkill();

	// 디폴트 스킬 애니메이션 시간, 생성자에서 GetPlayLength로 넘겨줌
	float SkillTime = 0.0f;

// Attack Replecation Section
protected:
	// 공격 가능 변수
	UPROPERTY()
	uint8 bCanAttack : 1;
};
