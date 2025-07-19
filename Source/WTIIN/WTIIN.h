// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

#define DEATHMATCH_GOAL_KILL_COUNT 30

#define Log_GetFuncName ANSI_TO_TCHAR(__FUNCTION__)
#define Log_GetLocalRole *(UEnum::GetValueAsString(TEXT("Engine.ENetRole"), GetLocalRole()))


DECLARE_LOG_CATEGORY_EXTERN(LogWTNetwork, Log, All);
DECLARE_LOG_CATEGORY_EXTERN(LogWTOrderCheck, Log, All);