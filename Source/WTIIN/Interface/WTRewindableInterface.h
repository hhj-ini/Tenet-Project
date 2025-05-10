// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CharacterStat/WTRewindState.h"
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
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Rewind") 
	void SaveRewindState(const FWTRewindState& NewState); 
	
	virtual void SaveRewindState_Implementation(const FWTRewindState& NewState) {}

	// 지정된 시간(예: 3초 전)의 상태로 복원합니다.
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Rewind")
	void RewindToState(const FWTRewindState& RewindState);

	virtual void RewindToState_Implementation(const FWTRewindState& RewindState) {}

};
