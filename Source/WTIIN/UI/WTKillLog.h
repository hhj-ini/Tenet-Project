  // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTKillLog.generated.h"

class UImage;
class ECharacterType;
/**
 * 
 */
UCLASS()
class WTIIN_API UWTKillLog : public UUserWidget
{
	GENERATED_BODY()
	
	
private:
	virtual void NativeConstruct() override;

	void SetKillCharacterImage();
	void SetKilledCharacterImage();

	void LoadCharacterImage(ECharacterType Type);

private:
	UPROPERTY(meta = (BindWidget))
	UImage* KillLogImage;

	UPROPERTY(meta = (BindWidget))
	UImage* KillCharacter;

	UPROPERTY(meta = (BindWidget))
	UImage* KilledCharacter;
};
