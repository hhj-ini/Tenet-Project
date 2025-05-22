// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTSelectCharacter.generated.h"

class UButton;
class UImage;

UENUM(BlueprintType)
enum class ECharacterType : uint8
{
	Enemy,
	Descent,
	Rico,
	Mad,
	Sley,
	Sig,
	Tabi,
	Force
};

/**
 * 
 */
UCLASS()
class WTIIN_API UWTSelectCharacter : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;

private:
	// 선택 시간
	float RemainingTime = 30.f;
	
	TMap<ECharacterType, UTexture2D*> CharacterPortraitMap;
	ECharacterType SelectedCharacter;
	FTimerHandle TimerHandle;

private:
	void EnableAllButtons();

	// 팀 초상화 이미지 바꾸기
	void ChangeAllyCharacterImage(int Index, ECharacterType Character);
	void ChangeEmemyCharacterImage(int Index, bool bReady);

	void UpdateTimerText();

private:

	// 타이머
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TimerText;

	// 버튼
	UPROPERTY(meta = (BindWidget))
	UButton* DescentButton;

	UPROPERTY(meta = (BindWidget))
	UButton* RicoButton;

	UPROPERTY(meta = (BindWidget))
	UButton* MadButton;

	UPROPERTY(meta = (BindWidget))
	UButton* SleyButton;

	UPROPERTY(meta = (BindWidget))
	UButton* SigButton;

	UPROPERTY(meta = (BindWidget))
	UButton* TabiButton;

	UPROPERTY(meta = (BindWidget))
	UButton* ForceButton;

	// 선택 완료 버튼
	UPROPERTY(meta = (BindWidget))
	UButton* CompleteButton;

	// 아군 팀 초상화
	UPROPERTY(meta = (BindWidget))
	UImage* AllyCharacter1;

	UPROPERTY(meta = (BindWidget))
	UImage* AllyCharacter2;

	UPROPERTY(meta = (BindWidget))
	UImage* AllyCharacter3;

	// 적군 팀 초상화
	UPROPERTY(meta = (BindWidget))
	UImage* EnemyCharacter1;

	UPROPERTY(meta = (BindWidget))
	UImage* EnemyCharacter2;

	UPROPERTY(meta = (BindWidget))
	UImage* EnemyCharacter3;

private:
	UFUNCTION()
	void OnDescentButtonClicked();

	UFUNCTION()
	void OnRicoButtonClicked();

	UFUNCTION()
	void OnMadButtonClicked();

	UFUNCTION()
	void OnSleyButtonClicked();

	UFUNCTION()
	void OnSigButtonClicked();

	UFUNCTION()
	void OnTabiButtonClicked();

	UFUNCTION()
	void OnForceButtonClicked();

	UFUNCTION()
	void OnCompleteButtonClicked();
};
