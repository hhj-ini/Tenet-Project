// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterPlayerMelee.h"
#include "Interface/WTRestoreBlockInterface.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "WTCharacterSley.generated.h"

USTRUCT()
struct FAttackEffectState
{
	GENERATED_BODY()

	// 실제 Niagara 컴포넌트
	UPROPERTY()
	UNiagaraComponent* Component = nullptr;

	// 남은 이동 거리
	float RemainingDistance = 0.f;

	// 초당 이동 속도
	float Speed = 0.f;

	// 이동 방향 (월드)
	FVector Direction = FVector::ZeroVector;
};


/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterSley : public AWTCharacterPlayerMelee, public IWTRestoreBlockInterface
{
	GENERATED_BODY()

public:
	AWTCharacterSley();

	virtual EWTSkillType GetSkillType() override;
	void SpawnAttackEffect();
	void PlayAttackEffect();

protected:
	virtual void BeginPlay() override;
	virtual void Attack() override;
	virtual void Tick(float DeltaTime) override;
	virtual void AttackWithDirection(float AttackAngleDegrees) override;

protected:
	

	// 이펙트 스폰용 타이머 핸들러
	FTimerHandle AttackEffectTimerHandle;

	// 이펙트 재생 딜레이 (초)
	UPROPERTY(EditDefaultsOnly, Category = VFX, meta = (ClampMin = "0", UIMin = "0"))
	float EffectDelay = 0.2f;

	// 공격 이펙트 (Niagara 시스템)
	UPROPERTY(EditDefaultsOnly, Category = VFX)
	UNiagaraSystem* MeleeAttackEffect;

	// 스킬 이펙트 (Niagara 시스템)
	UPROPERTY(EditDefaultsOnly, Category = VFX)
	UNiagaraSystem* DashSkillEffect;

	UPROPERTY()
	UNiagaraComponent* DashEffectComponent;

	// 이펙트 이동 거리 (유닛)
	UPROPERTY(EditDefaultsOnly, Category = VFX, meta = (ClampMin = "0.0"))
	float AttackEffectMoveDistance = 200.f;

	// 이펙트 이동 속도 (유닛/초)
	UPROPERTY(EditDefaultsOnly, Category = VFX, meta = (ClampMin = "0.0"))
	float AttackEffectMoveSpeed = 3000.f;

private:
	// 액티브 이펙트 상태 리스트
	UPROPERTY()
	TArray<FAttackEffectState> ActiveEffects;

protected:
	virtual void AttackHitCheck() override;

	// 근접 공격에 디버프를 적용시킬 함수
	void ApplySlowDebuffToTarget(AWTCharacterBase* Target, float SlowPercentage, float Duration);

protected:
	// Sley 돌진 스킬 구현
	virtual void ExecuteSkill() override;

	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other,
		UPrimitiveComponent* OtherComp, bool bSelfMoved,
		FVector HitLocation, FVector HitNormal,
		FVector NormalImpulse, const FHitResult& Hit) override;

	// 돌진 후 이동을 정지하기 위한 함수
	void StopDashing();

	// 돌진 중임을 나타내는 플래그
	bool bIsDashing;

	// 돌진 시작 시 고정할 회전값
	FRotator DashRotation;    

protected:
	// 돌진 스킬의 거리와 지속 시간을 쉽게 수정할 수 있도록 UPROPERTY로 노출
	UPROPERTY(EditDefaultsOnly, Category = "Skill|Dash")
	float DashDistance;

	UPROPERTY(EditDefaultsOnly, Category = "Skill|Dash")
	float DashDuration;

	// 충돌 시 knockback 거리 (에디터에서 조절 가능)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dash")
	float KnockbackScale;

private:
	UFUNCTION(Server, Reliable)
	void ServerRPCSleyAttackHit(const FHitResult& HitResult, float HitCheckTime);

public:
	virtual float GetAttackIndicatorStartOffset() const override
	{
		return 0.f;
	}
};
