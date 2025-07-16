// Fill out your copyright notice in the Description page of Project Settings.


#include "GameData/WTSaveInfo.h"

FText UWTSaveInfo::GetPlayerName()
{
	return FText::FromString(PlayerName);
}
