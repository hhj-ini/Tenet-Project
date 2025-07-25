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

	UPROPERTY()
	ETutorialStatus CurrentStatus = ETutorialStatus::None;

	UFUNCTION()
	void RegisterInputWidget(class UWTInput* InputWidget);

	void ChangeStatus(ETutorialStatus Status);

	void OpenMainMenu();

	void SetBAIndicatorVisible(bool Mode);

private:
	uint8 bIsAlreadyPlayed = false;

	UFUNCTION()
	void OnTriggerBeginOverlap(AActor* OverlappedActor, AActor* OtherActor);

	UFUNCTION()
	void OnTutorialBADestroyed(AActor* DestroyedActor);

	UFUNCTION()
	void OnTutorialEnemyCharacterDied(class AWTTutorialEnemyCharacter* InDeadCharacter);

	UFUNCTION()
	void OnTutorialBARestored(AActor* RestoredActor);

	UPROPERTY()
	TArray<class AWTBreakableBlockActor*> BreakableActors;

	UPROPERTY()
	class AWTTutorialEnemyCharacter* TutorialEnemyCharacter;

	UPROPERTY()
	TSubclassOf<AWTTutorialEnemyCharacter> EnemyCharacterClass;

	UFUNCTION()
	void HandleInputWidgetClosed();

	void SpawnTutorialEnemyCharacter();

	void AddButtonWidgetToViewport();

	class AWTTutorialController* GetPC();

	class AWTBALocationIndicator* SpawnBAIndicator(FVector Location);

	FTimerHandle MainMenuTimerHandle;

	TSubclassOf<class UWTPracticeMode> PracticeModeWidgetClass;

	UWTPracticeMode* PracticeModeWidget;
};
