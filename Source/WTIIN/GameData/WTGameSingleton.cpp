#include "WTGameSingleton.h"
#include "Engine/DataTable.h"
#include "UObject/ConstructorHelpers.h"
#include <windows.h>

DEFINE_LOG_CATEGORY(LogWTGameSingleton);

UWTGameSingleton::UWTGameSingleton()
{
	static ConstructorHelpers::FObjectFinder<UDataTable> DataTableRef(TEXT("/Script/Engine.DataTable'/Game/WTIIN/GameData/WTCharacterStatTable.WTCharacterStatTable'"));
	if (DataTableRef.Succeeded() && DataTableRef.Object)
	{
		const UDataTable* DataTable = DataTableRef.Object;
		FString ContextString; // FindRow 함수에 필요한 컨텍스트 스트링 (로그용)
		// DataTable에 포함된 모든 키를 로그로 출력합니다.
		for (const TPair<FName, uint8*>& RowPair : DataTable->GetRowMap())
		{
			UE_LOG(LogWTGameSingleton, Log, TEXT("Found stat key: %s"), *RowPair.Key.ToString());
			// DataTable에서 각 Row를 안전하게 가져옵니다.
			if (FWTCharacterBaseStat* Stat = DataTable->FindRow<FWTCharacterBaseStat>(RowPair.Key, ContextString, false))
			{
				CharacterBaseStatMap.Add(RowPair.Key, *Stat);
			}
			else
			{
				UE_LOG(LogWTGameSingleton, Warning, TEXT("Failed to find row for key: %s"), *RowPair.Key.ToString());
			}
		}
	}
	else
	{
		UE_LOG(LogWTGameSingleton, Error, TEXT("Failed to load DataTable for Character Stats"));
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
