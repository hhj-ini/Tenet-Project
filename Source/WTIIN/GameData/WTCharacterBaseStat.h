
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "WTCharacterBaseStat.generated.h"

USTRUCT(BlueprintType)
struct FWTCharacterBaseStat : public FTableRowBase
{
	GENERATED_BODY()

public:
	FWTCharacterBaseStat() : MaxHp(0.0f), MaxEnergy(0.0f), AttackDamage(0.0f), AttackSpeed(0.0f), MovementSpeed(0.0f), SkillCooldown(0.0f) {}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float MaxHp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float MaxEnergy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float AttackDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float AttackSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float MovementSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float SkillCooldown;

	FWTCharacterBaseStat operator+(const FWTCharacterBaseStat& Other) const
	{
		FWTCharacterBaseStat Result;
		Result.MaxHp = this->MaxHp + Other.MaxHp;
		Result.MaxEnergy = this->MaxEnergy + Other.MaxEnergy;
		Result.AttackDamage = this->AttackDamage + Other.AttackDamage;
		Result.AttackSpeed = this->AttackSpeed + Other.AttackSpeed;
		Result.MovementSpeed = this->MovementSpeed + Other.MovementSpeed;
		Result.SkillCooldown = this->SkillCooldown + Other.SkillCooldown;
		return Result;
	}

};
