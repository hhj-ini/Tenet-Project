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
	virtual void NativeConstruct() override;

	FORCEINLINE void SetOwningActor(AActor* NewOwner) { OwningActor = NewOwner; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Actor")
	TObjectPtr<AActor> OwningActor;

// Widget Section
public:
	void AddFadeOutWidgetToViewport();

	UFUNCTION()
	virtual void OnFadeOutWidgetFinished();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTFadeOut> FadeOutWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	class UWTFadeOut* FadeOutWidget;


// Sound Section
public:
	void PlayNextButtonSound();
	void PlaySelectCharacterSound();
	void PlayFixCharacterSound();
	void PlayAlreadySelectedSound();
	void PlaySelectLevelSound();
	void PlayMatchingCompleteSound();
	void PlayNextScriptSound();
	void PlayKillLogSound();
	void PlayGameOverSound();

protected:
	class AWTSoundController* GetWTPC();
};
