#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "WTCharacterBaseStat.generated.h"

USTRUCT(BlueprintType)
struct FWTCharacterBaseStat : public FTableRowBase
{
	GENERATED_BODY()

public:
	FWTCharacterBaseStat()
		: MaxHp(0.0f)
		, AutoGenHp(0.0f)
		, AttackDamage(0.0f)
		, AttackSpeed(0.0f)
		, MovementSpeed(0.0f)
		, MaxEnergy(0.0f)
		, HitEnergy(0.0f)
		, AutoGenEnergy(0.0f)
		, SkillCooldown(0.0f)
		, AttackRange(0.0f)
		, AttackTypeFlag(0.0f)
	{
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float MaxHp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float AutoGenHp;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float AttackDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float AttackSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float MovementSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float MaxEnergy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float HitEnergy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float AutoGenEnergy;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float SkillCooldown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float AttackRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float AttackTypeFlag; // 0 - melee, 1 - ranged

	FWTCharacterBaseStat operator+(const FWTCharacterBaseStat& Other) const
	{
		const float* const ThisPtr = reinterpret_cast<const float* const>(this);
		const float* const OtherPtr = reinterpret_cast<const float* const>(&Other);

		FWTCharacterBaseStat Result;
		float* ResultPtr = reinterpret_cast<float*>(&Result);
		int32 StatNum = sizeof(FWTCharacterBaseStat) / sizeof(float);
		for (int32 i = 0; i < StatNum; i++)
		{
			ResultPtr[i] = ThisPtr[i] + OtherPtr[i];
		}

		return Result;
	}
};
