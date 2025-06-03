// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTEnum.h"
#include "Blueprint/UserWidget.h"
#include "WTBattleResult.generated.h"

class UButton;
class UImage;

/**
 * 
 */
UCLASS()
class WTIIN_API UWTBattleResult : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	
private:
	UFUNCTION()
	void OnNextButtonClicked();

	void SetCharacterArray();

	void MappingMaterialToImage();

	TArray <TPair<ECharacterType, class AWTCharacterPreviewActor*>> AllyCharacterArray;
	TArray <TPair<ECharacterType, class AWTCharacterPreviewActor*>> EnemyCharacterArray;

private:
	UPROPERTY(meta = (BindWidget))
	UButton* NextButton;
	
	UPROPERTY(meta = (BindWidget))
	UImage* ImageBackground;

	UPROPERTY(meta = (BindWidget))
	UImage* ImageBanner;

	UPROPERTY(meta = (BindWidget))
	UImage* ImageResultText;

private:
	UPROPERTY(meta = (BindWidget))
	UImage* AllyCharacter1;

	UPROPERTY(meta = (BindWidget))
	UImage* AllyCharacter2;

	UPROPERTY(meta = (BindWidget))
	UImage* AllyCharacter3;

	UPROPERTY(meta = (BindWidget))
	UImage* EnemyCharacter1;

	UPROPERTY(meta = (BindWidget))
	UImage* EnemyCharacter2;

	UPROPERTY(meta = (BindWidget))
	UImage* EnemyCharacter3;

	UPROPERTY()
	UMaterialInterface* BaseMaterial;
};
