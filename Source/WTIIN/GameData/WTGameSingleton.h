#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "GameData/WTCharacterBaseStat.h"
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

	// 캐릭터 이름을 Key로 스텟 데이터를 가져오는 함수
	FORCEINLINE FWTCharacterBaseStat GetCharacterStat(const FName& InCharacterName) const
	{
		if (const FWTCharacterBaseStat* FoundStat = CharacterBaseStatMap.Find(InCharacterName))
		{
			return *FoundStat;
		}
		return FWTCharacterBaseStat();
	}

private:
	// DataTable에서 읽어온 캐릭터 스텟 데이터를 이름(Key)와 함께 저장
	TMap<FName, FWTCharacterBaseStat> CharacterBaseStatMap;
};
