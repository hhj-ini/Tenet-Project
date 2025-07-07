// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/WTLocalPlayerSaveSubsystem.h"
#include "WTLocalPlayerSaveSubsystem.h"
#include "GameData/WTSaveInfo.h"
#include "Kismet/GameplayStatics.h"

void UWTLocalPlayerSaveSubsystem::SavePlayerName(const FString& Name)
{
	UWTSaveInfo* Save = Cast<UWTSaveInfo>(UGameplayStatics::CreateSaveGameObject(UWTSaveInfo::StaticClass()));
	Save->PlayerName = Name;
	UGameplayStatics::SaveGameToSlot(Save, ("WTLocalSave"), 0);
}

FString UWTLocalPlayerSaveSubsystem::LoadPlayerName()
{
	if (UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
	{
		auto Load = Cast<UWTSaveInfo>(UGameplayStatics::LoadGameFromSlot(TEXT("WTLocalSave"), 0));
		if (Load) return Load->PlayerName;
	}
	return TEXT("");
}
