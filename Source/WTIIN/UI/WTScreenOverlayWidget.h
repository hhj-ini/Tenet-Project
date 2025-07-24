// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTScreenOverlayWidget.generated.h"


class UTextBlock;
/**
 * 
 */
UCLASS()
class WTIIN_API UWTScreenOverlayWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetStateText(FText NewText);
	
private:
	UPROPERTY(meta = (BindWidget))
	UTextBlock* StateText;
	
};
