// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTRewindState.generated.h"

USTRUCT(BlueprintType)
struct FWTRewindState
{
    GENERATED_BODY()

    // 현재 시간 (초 단위)
    UPROPERTY()
    float TimeStamp;

    // 위치와 회전
    UPROPERTY()
    FVector Location;

    UPROPERTY()
    FRotator Rotation;

    // 캐릭터의 스탯 (예: HP, Energy)
    UPROPERTY()
    float HP;

    UPROPERTY()
    float Energy;

    // 필요에 따라 추가 데이터...

    FWTRewindState()
        : TimeStamp(0.f)
        , Location(FVector::ZeroVector)
        , Rotation(FRotator::ZeroRotator)
        , HP(0.f)
        , Energy(0.f)
    { }
};