// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WTBGMManager.generated.h"

UCLASS()
class WTIIN_API AWTBGMManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWTBGMManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY()
	UAudioComponent* AudioComponent;

public:	
	bool LoadBGM();
	bool LoadBGM(FString* Path);

	void PlayBGM();

	UPROPERTY()
	USoundBase* BGMSound;
	
};
