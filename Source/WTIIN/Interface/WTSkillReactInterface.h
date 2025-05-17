// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"

#include "WTSkillReactInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UWTSkillReactInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class WTIIN_API IWTSkillReactInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	virtual void OnEnterSkillArea(FName SkillId) = 0;
	virtual void OnLeaveSkillArea(FName SkillId) = 0;
};
