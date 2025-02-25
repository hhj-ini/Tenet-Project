// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameData/WTCharacterBaseStat.h"

#include "WTCharacterStatComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnHpZeroDelegate);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnHpChangedDelegate, float /*CurrentHp*/);

DECLARE_MULTICAST_DELEGATE(FOnEnergyZeroDelegate);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnEnergyChangedDelegate, float /*CurrentEnergy*/);

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnStatChangedDelegate, const FWTCharacterBaseStat& /*BaseStat*/, const FWTCharacterBaseStat& /*ModifierStat*/);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WTIIN_API UWTCharacterStatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UWTCharacterStatComponent();



protected:
	virtual void InitializeComponent() override;

	// 리플리케이션 등록 함수
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

// Hp Section
public:
	FOnHpZeroDelegate OnHpZero;
	FOnHpChangedDelegate OnHpChanged;
	FOnEnergyZeroDelegate OnEnergyZero;
	FOnEnergyChangedDelegate OnEnergyChanged;
	FOnStatChangedDelegate OnStatChanged;

	// 스텟 설정 및 접근 함수
	FORCEINLINE void SetBaseStat(const FWTCharacterBaseStat& InBaseStat) { BaseStat = InBaseStat; OnStatChanged.Broadcast(GetBaseStat(), GetModifierStat()); }
	FORCEINLINE void SetModifierStat(const FWTCharacterBaseStat& InModifierStat) { ModifierStat = InModifierStat; OnStatChanged.Broadcast(GetBaseStat(), GetModifierStat()); }
	FORCEINLINE void SetCharacter(FName CharName);

	FORCEINLINE const FWTCharacterBaseStat& GetBaseStat() const { return BaseStat; }
	FORCEINLINE const FWTCharacterBaseStat& GetModifierStat() const { return ModifierStat; }
	FORCEINLINE FWTCharacterBaseStat GetTotalStat() const { return BaseStat + ModifierStat; }
	FORCEINLINE FName GetCharacterName() const { return CharacterName; }
	FORCEINLINE float GetCurrentHp() { return CurrentHp; }
	FORCEINLINE float GetCurrentEnergy() { return CurrentEnergy; }

	FORCEINLINE float GetAttackRadius() const { return AttackRadius; }
	FORCEINLINE float GetAttackRange() const { return AttackRange; }

	float ApplyDamage(float InDamage);
	float ConsumeEnergy(float EnergyCost);
	void RegenerateEnergy();
	void RegenerateHp();

protected:
	void SetHp(float NewHp);
	void SetEnergy(float NewEnergy);

	// 캐릭터 식별자 (DataTable의 Row Key로 사용)
	UPROPERTY(Transient, VisibleInstanceOnly, Category = Stat)
	FName CharacterName;

	// 현재 체력 및 에너지
	UPROPERTY(Transient, ReplicatedUsing = OnRep_CurrentHp, VisibleInstanceOnly, Category = Stat)
	float CurrentHp;

	UPROPERTY(Transient, ReplicatedUsing = OnRep_CurrentEnergy, VisibleInstanceOnly, Category = Stat)
	float CurrentEnergy;

	// 공격 사거리 스텟
	UPROPERTY(VisibleInstanceOnly, Category = Stat, Meta = (AllowPrivateAccess = "true"))
	float AttackRadius;

	UPROPERTY(VisibleInstanceOnly, Category = Stat, Meta = (AllowPrivateAccess = "true"))
	float AttackRange;

	// 기본 스텟과 수정 스텟 (싱글톤에서 불러온 데이터를 기반으로 초기화)
	UPROPERTY(Transient, ReplicatedUsing = OnRep_BaseStat, VisibleInstanceOnly, Category = Stat, Meta = (AllowPrivateAccess = "true"))
	FWTCharacterBaseStat BaseStat;

	UPROPERTY(Transient, /* ReplicatedUsing = OnRep_ModifierStat, */ VisibleInstanceOnly, Category = Stat, Meta = (AllowPrivateAccess = "true"))
	FWTCharacterBaseStat ModifierStat;
	// 게임 진행 중 스탯 변경될 일 있으면 주석 내용 구현 필요

	FTimerHandle EnergyRecoveryTimerHandle;
	FTimerHandle HpRecoveryTimerHandle;

// Stat Replication Section / 스텟 리플리케이션 섹션
protected:
	UFUNCTION()
	void OnRep_BaseStat();


	// 게임 진행 중 스탯 변경될 일 있으면 주석 내용 구현 필요. (버프나 게임 중 아이템 획득 가능한 시스템 생긴다면 ..)
	//UFUNCTION()
	//void OnRep_ModifierStat();

	UFUNCTION()
	void OnRep_CurrentHp();

	UFUNCTION()
	void OnRep_CurrentEnergy();


};
