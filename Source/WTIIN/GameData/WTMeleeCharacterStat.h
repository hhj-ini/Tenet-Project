#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "WTCharacterBaseStat.h"
#include "WTMeleeCharacterStat.generated.h"

USTRUCT(BlueprintType)
struct FWTMeleeCharacterStat : public FTableRowBase
{
	GENERATED_BODY()

public:
	FWTMeleeCharacterStat()
		: MeleeAttackRange(0.0f)
	{
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float MeleeAttackRange;

	FWTMeleeCharacterStat operator+(const FWTMeleeCharacterStat& Other) const
	{
		FWTMeleeCharacterStat Result;
		Result.MeleeAttackRange = this->MeleeAttackRange + Other.MeleeAttackRange;
		return Result;
	}
};
