#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "GameData/WTCharacterBaseStat.h"
#include "GameData/WTMeleeCharacterStat.h"
#include "GameData/WTRangedCharacterStat.h"
#include "WTGameSingleton.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogWTGameSingleton, Error, All);

/**
 * 게임 전체에서 사용할 싱글톤. 캐릭터 이름을 Key로 스텟 데이터를 관리합니다.
 */
UCLASS()
class WTIIN_API UWTGameSingleton : public UObject
{
	GENERATED_BODY()

public:
	UWTGameSingleton();
	static UWTGameSingleton& Get();

	// 공통 스탯 접근 함수
	FORCEINLINE FWTCharacterBaseStat GetCharacterStat(const FName& InCharacterName) const
	{
		if (const FWTCharacterBaseStat* Found = CharacterBaseStatMap.Find(InCharacterName))
		{
			return *Found;
		}
		return FWTCharacterBaseStat();
	}

	//// 근접 전용 스탯 접근 함수
	//FORCEINLINE FWTMeleeCharacterStat GetMeleeCharacterStat(const FName& InCharacterName) const
	//{
	//	if (const FWTMeleeCharacterStat* Found = MeleeCharacterStatMap.Find(InCharacterName))
	//	{
	//		return *Found;
	//	}
	//	return FWTMeleeCharacterStat();
	//}

	//// 원거리 전용 스탯 접근 함수
	//FORCEINLINE FWTRangedCharacterStat GetRangedCharacterStat(const FName& InCharacterName) const
	//{
	//	if (const FWTRangedCharacterStat* Found = RangedCharacterStatMap.Find(InCharacterName))
	//	{
	//		return *Found;
	//	}
	//	return FWTRangedCharacterStat();
	//}

private:
	// 공통 스탯 저장 (모든 캐릭터의 기본 스탯) 
	TMap<FName, FWTCharacterBaseStat> CharacterBaseStatMap;

	//// 근접 캐릭터 특화 스탯 저장 
	//TMap<FName, FWTMeleeCharacterStat> MeleeCharacterStatMap; 

	//// 원거리 캐릭터 특화 스탯 저장 
	//TMap<FName, FWTRangedCharacterStat> RangedCharacterStatMap; 
};
