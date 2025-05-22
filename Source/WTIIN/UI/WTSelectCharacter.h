// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTSelectCharacter.generated.h"

UENUM(BlueprintType)
enum class ECharacterType : uint8
{
	None,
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
	float SelectTime = 30.f;
	
	ECharacterType SelectedCharacter;

private:
	UPROPERTY(meta = (BindWidget))
	class UTextBlock* TimerText;

	UPROPERTY(meta = (BindWidget))
	class UButton* DescentButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* RicoButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* MadButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* SleyButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* SigButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* TabiButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* ForceButton;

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
};
