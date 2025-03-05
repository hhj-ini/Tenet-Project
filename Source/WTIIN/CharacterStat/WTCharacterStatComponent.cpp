// Fill out your copyright notice in the Description page of Project Settings.

#include "CharacterStat/WTCharacterStatComponent.h"
#include "GameData/WTGameSingleton.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "WTIIN.h"

// Sets default values for this component's properties
UWTCharacterStatComponent::UWTCharacterStatComponent()
{
	AttackRadius = 40.0f;
	bWantsInitializeComponent = true;

	// 리플리케이션 설정 
	SetIsReplicatedByDefault(true);

}

void UWTCharacterStatComponent::InitializeComponent()
{
	Super::InitializeComponent();

	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(EnergyRecoveryTimerHandle, this, &UWTCharacterStatComponent::RegenerateEnergy, 1.0f, true);
		GetWorld()->GetTimerManager().SetTimer(HpRecoveryTimerHandle, this, &UWTCharacterStatComponent::RegenerateHp, 1.0f, true);
	}

}

// 리플리케이션 등록 함수
void UWTCharacterStatComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(UWTCharacterStatComponent, BaseStat);
	DOREPLIFETIME(UWTCharacterStatComponent, CurrentHp);
	DOREPLIFETIME(UWTCharacterStatComponent, CurrentEnergy);
}

void UWTCharacterStatComponent::SetCharacter(FName CharName) {
	if (!CharName.IsNone()) {
		CharacterName = CharName; 
		
		FWTCharacterBaseStat CommonStat = UWTGameSingleton::Get().GetCharacterStat(CharacterName); 
		checkf(CommonStat.MaxHp > 0.0f, TEXT("Character stat for %s is invalid!"), *CharacterName.ToString()); SetBaseStat(CommonStat);
			// AttackTypeFlag에 따라 특화 스탯을 불러와 병합
			if (CommonStat.AttackTypeFlag == 0.0f) // 근접 캐릭터인 경우
			{
				FWTCharacterBaseStat MeleeStat = UWTGameSingleton::Get().GetCharacterStat(CharacterName);
				AttackRange = MeleeStat.AttackRange;
			}
			else if (CommonStat.AttackTypeFlag == 1.0f) // 원거리 캐릭터인 경우
			{
				FWTCharacterBaseStat RangedStat = UWTGameSingleton::Get().GetCharacterStat(CharacterName);
				AttackRange = RangedStat.AttackRange;
			}
			else
			{
				// 기본값 사용 또는 오류 처리
			}

		SetHp(CommonStat.MaxHp);
		SetEnergy(CommonStat.MaxEnergy);

		UE_LOG(LogTemp, Log, TEXT("Character %s is successfully set."), *CharacterName.ToString());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("CharacterName is not set in %s"), *GetOwner()->GetName());
	}
}

float UWTCharacterStatComponent::ApplyDamage(float InDamage)
{
	const float PrevHp = CurrentHp;
	const float ActualDamage = FMath::Clamp<float>(InDamage, 0, InDamage);

	SetHp(PrevHp - ActualDamage);
	if (CurrentHp <= KINDA_SMALL_NUMBER)
	{
		OnHpZero.Broadcast();
	}

	return ActualDamage;
}

void UWTCharacterStatComponent::SetHp(float NewHp)
{
	if (GetOwner()->HasAuthority())
	{	// 체력 변경은 서버에서만
		CurrentHp = FMath::Clamp<float>(NewHp, 0.0f, BaseStat.MaxHp);
		if (GetNetMode() == ENetMode::NM_Standalone)
		{
			OnHpChanged.Broadcast(CurrentHp);
		}
	}
}

float UWTCharacterStatComponent::ConsumeEnergy(float EnergyCost)
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s - EnergyCost : %f"), Log_GetFuncName, EnergyCost);
	const float PrevMp = CurrentEnergy;
	const float ActualConsumedEnergy = FMath::Clamp<float>(EnergyCost, 0, EnergyCost);

	SetEnergy(PrevMp - ActualConsumedEnergy);
	/*if (CurrentEnergy <= KINDA_SMALL_NUMBER)
	{
		OnEnergyZero.Broadcast();
	}*/

	return ActualConsumedEnergy;
}

void UWTCharacterStatComponent::SetEnergy(float NewEnergy)
{
	if (GetOwner()->HasAuthority())
	{	// 에너지 변경은 서버에서만
		CurrentEnergy = FMath::Clamp<float>(NewEnergy, 0.0f, BaseStat.MaxEnergy);	
		if (GetNetMode() == ENetMode::NM_Standalone)
		{
			OnEnergyChanged.Broadcast(CurrentEnergy);
		}
	}
	
}



void UWTCharacterStatComponent::RegenerateEnergy()
{
	if (GetOwner()->HasAuthority())
	{
		if (CurrentEnergy < BaseStat.MaxEnergy) {
			SetEnergy(CurrentEnergy + BaseStat.AutoGenEnergy);
		}
	}
}

void UWTCharacterStatComponent::RegenerateHp()
{
	if (GetOwner()->HasAuthority())
	{	
		if (CurrentHp < BaseStat.MaxHp)
		{
			SetHp(CurrentHp + BaseStat.AutoGenHp);
		}
	}
}


//========================================================================================================================
// Stat Replicate Section / 스탯 리플리케이트 섹션
//======================================================================================================================== 
void UWTCharacterStatComponent::OnRep_BaseStat()
{

}

void UWTCharacterStatComponent::OnRep_CurrentHp()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
	OnHpChanged.Broadcast(CurrentHp);	
}

void UWTCharacterStatComponent::OnRep_CurrentEnergy()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
	OnEnergyChanged.Broadcast(CurrentEnergy);
}

