#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "WTCharacterBaseStat.h"
#include "WTRangedCharacterStat.generated.h"

USTRUCT(BlueprintType)
struct FWTRangedCharacterStat : public FTableRowBase
{
	GENERATED_BODY()

public:
	FWTRangedCharacterStat()
		: RangedAttackRange(0.0f)
	{
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Stat)
	float RangedAttackRange;

	FWTRangedCharacterStat operator+(const FWTRangedCharacterStat& Other) const
	{
		FWTRangedCharacterStat Result;
		Result.RangedAttackRange = this->RangedAttackRange + Other.RangedAttackRange;
		return Result;
	}
};
