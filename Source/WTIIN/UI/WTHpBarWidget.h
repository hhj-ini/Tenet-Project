// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTUserWidget.h"
#include "WTHpBarWidget.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTHpBarWidget : public UWTUserWidget
{
	GENERATED_BODY()
	
public:
	UWTHpBarWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void NativeConstruct() override;

public:
	FORCEINLINE void SetMaxHp(float NewMaxHp) { MaxHp = NewMaxHp; }
	void UpdateHpBar(float NewCurrentHp);

	UFUNCTION(BlueprintCallable, Category = "HPBar")
	void SetBarColor(const FLinearColor& NewColor);

protected:
	UPROPERTY()
	TObjectPtr<class UProgressBar> HpProgressBar;

	UPROPERTY()
	float MaxHp;
};
