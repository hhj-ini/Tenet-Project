// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerStart.h"
#include "WTPlayerStart.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTPlayerStart : public APlayerStart
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Team Settings")
	bool Team;		// 0 = Red / 1 = Blue
	
};
