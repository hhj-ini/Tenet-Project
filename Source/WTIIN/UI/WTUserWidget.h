// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTUserWidget.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTUserWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	FORCEINLINE void SetOwningActor(AActor* NewOwner) { OwningActor = NewOwner; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Actor")
	TObjectPtr<AActor> OwningActor;

// Sound Section
public:
	void PlayNextButtonSound();
	void PlaySelectCharacterSound();
	void PlayFixCharacterSound();
	void PlayAlreadySelectedSound();

	void PlaySelectLevelSound();
	void PlayMatchingCompleteSound();

protected:
	class AWTPlayerControllerBase* GetWTPC();
	class AWTMainMenuController* GetMainMenuWTPC();
};
