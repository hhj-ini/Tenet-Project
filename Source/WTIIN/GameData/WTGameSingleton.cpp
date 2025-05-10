#include "WTGameSingleton.h"
#include "Engine/DataTable.h"
#include "UObject/ConstructorHelpers.h"

DEFINE_LOG_CATEGORY(LogWTGameSingleton);

UWTGameSingleton::UWTGameSingleton()
{
	FString ContextString;

	// 공통 스탯 테이블 로드
	static ConstructorHelpers::FObjectFinder<UDataTable> BaseTableRef(TEXT("/Script/Engine.DataTable'/Game/WTIIN/GameData/WTCharacterBaseStatTable.WTCharacterBaseStatTable'"));
	if (BaseTableRef.Succeeded() && BaseTableRef.Object)
	{
		const UDataTable* DataTable = BaseTableRef.Object;
		for (const TPair<FName, uint8*>& RowPair : DataTable->GetRowMap())
		{
			if (FWTCharacterBaseStat* Stat = DataTable->FindRow<FWTCharacterBaseStat>(RowPair.Key, ContextString, false))
			{
				CharacterBaseStatMap.Add(RowPair.Key, *Stat);
			}
		}
	}
	else
	{
		UE_LOG(LogWTGameSingleton, Error, TEXT("Failed to load Base Stat DataTable"));
	}
}

UWTGameSingleton& UWTGameSingleton::Get()
{
	// GEngine->GameSingleton에 등록된 싱글톤 객체를 캐스팅해서 사용
	UWTGameSingleton* Singleton = Cast<UWTGameSingleton>(GEngine->GameSingleton);
	if (Singleton)
	{
		return *Singleton;
	}

	UE_LOG(LogWTGameSingleton, Error, TEXT("Invalid Game Singleton"));
	// 문제가 발생하면 임시로 새 객체를 생성 (가능한 상황이 아니어야 합니다)
	return *NewObject<UWTGameSingleton>();
}
