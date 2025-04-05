// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Actor/WTRewindState.h"
#include "WTRewindableInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UWTRewindableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class WTIIN_API IWTRewindableInterface
{
	GENERATED_BODY()

public:
    // 현재 상태를 스냅샷으로 저장합니다.
    virtual void SaveRewindState(const FWTRewindState& NewState) = 0;

    // 지정된 시간(예: 3초 전)의 상태로 복원합니다.
    virtual void RewindToState(const FWTRewindState& RewindState) = 0;
};
