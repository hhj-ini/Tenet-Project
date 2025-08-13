// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTEnum.h"
#include "UI/WTUserWidget.h"
#include "WTBattleResult.generated.h"

class UButton;
class UImage;
class UTextBlock;
class UHorizontalBox;
class AWTCharacterPreviewActor;
class UCanvasPanel;

DECLARE_DELEGATE(FOnNextButtonClick);
DECLARE_DELEGATE(FOnReplayButtonClick);

/*
* README
 SetBattleResult()를 호출하기 전에 꼭 SetCharacterArray()를 먼저 호출하고 사용해주세요 !
 */
UCLASS()
class WTIIN_API UWTBattleResult : public UWTUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

	void SetCharacterArray(const TMultiMap<uint8, ECharacterType> InCharTeamInfoMap);

	// True - Win / False - Defeat
	void SetBattleResult(bool Result);

	void SetTextKill(int32 Value);
	void SetTextDeath(int32 Value);
	void SetTextDealAmount(int32 Value);
	void SetOtherPlayerResult(uint8 InTeam, ECharacterType InCharType, FString InNickname, int32 InKill, int32 InDeath, int32 InDamage);
	void SetMyResult(FString InNickName, int32 InKill, int32 InDeath, int32 InDamage);
	void SetOtherPlayerNickname();

private:
	UFUNCTION()
	void OnNextButtonClicked();

	UFUNCTION()
	void OnReplayButtonClicked();

	TArray<ECharacterType> AllyCharacterType;
	TArray<ECharacterType> EnemyCharacterType;

	TArray<AWTCharacterPreviewActor*> AllyCharacterActors;
	TArray<AWTCharacterPreviewActor*> EnemyCharacterActors;

	TArray<UImage*> AllyCharacterImages;
	TArray<UImage*> EnemyCharacterImages;

	TArray<FString> AllyRTPaths;
	TArray<FString> EnemyRTPaths;

	void SpawnPreviewActor();

	void MappingMaterialToImage();

	uint8 PageNum = 0;

private:
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* InfoCanvasPanel;

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* NextButtonCanvas;

private:
	UPROPERTY(meta = (BindWidget))
	UButton* NextButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ReplayButton;
	
	UPROPERTY(meta = (BindWidget))
	UImage* ImageBackground;

	UPROPERTY(meta = (BindWidget))
	UImage* ImageBanner;

	UPROPERTY(meta = (BindWidget))
	UImage* ImageResultText;

public:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TextKill;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TextDeath;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TextDealAmount;

private:
	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* AllyPlayer1;	// AllyCharacter2에 해당

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* AllyPlayer2;	// AllyCharacter3에 해당

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* EnemyPlayer1;	// EnemyCharacter1에 해당

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* EnemyPlayer2;	// EnemyCharacter2에 해당

	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* EnemyPlayer3;	// EnemyCharacter3에 해당

	UPROPERTY()
	TArray<UHorizontalBox*> AllyResultArr;

	UPROPERTY()
	TArray<UHorizontalBox*> EnemyResultArr;

private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* MyNicknameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* AllyNicknameText1;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* AllyNicknameText2;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* EnemyNicknameText1;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* EnemyNicknameText2;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* EnemyNicknameText3;

	UPROPERTY()
	TArray<TObjectPtr<UTextBlock>> AllyNicknameArr;

	UPROPERTY()
	TArray<TObjectPtr<UTextBlock>> EnemyNicknameArr;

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

private:
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* ToNext;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* ToNextCharSpace;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* ToNextPlayResult;

// Delegate Section
public:
	FOnNextButtonClick OnNextButtonClickDelegate;
	FOnReplayButtonClick OnReplayButtonClickDelegate;

// Sound Section
public:
	void SetBGM();
};
