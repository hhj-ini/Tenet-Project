// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WTEnum.h"
#include "WTTutorialGamemode.generated.h"

/**
 * 
 */



UCLASS()
class WTIIN_API AWTTutorialGamemode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AWTTutorialGamemode();

	virtual void BeginPlay() override;

	void SetPC(class AWTTutorialController* InPC);

	UPROPERTY()
	ETutorialStatus CurrentStatus = ETutorialStatus::None;

private:
	UFUNCTION()
	void OnTriggerBeginOverlap(AActor* OverlappedActor, AActor* OtherActor);

	void ChangeStatus(ETutorialStatus Status);

	class AWTTutorialController* PC;
};
