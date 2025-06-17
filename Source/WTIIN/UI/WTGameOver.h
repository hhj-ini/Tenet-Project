// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTGameOver.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTGameOver : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

	
private:
	UPROPERTY(meta = (BindWidget))
	class UImage* TextImage;
	
};
