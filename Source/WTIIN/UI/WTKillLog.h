  // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTEnum.h"
#include "WTKillLog.generated.h"

class UImage;
/**
 * 
 */
UCLASS()
class WTIIN_API UWTKillLog : public UUserWidget
{
	GENERATED_BODY()
	
private:
	// 블루팀이 킬하면 파란색 배경, 레드팀이 킬하면 붉은색 배경
	// True가 블루, false가 레드 
	void SetKillTeam(bool Team);
	// 킬한 캐릭터 이미지 변경
	void SetKillCharacterImage(ECharacterType Character);
	// 킬 당한 캐릭터 이미지 변경
	void SetKilledCharacterImage(ECharacterType Character);

	UTexture2D* LoadCharacterImage(ECharacterType Character);

private:
	UPROPERTY(meta = (BindWidget))
	UImage* KillLogImage;

	UPROPERTY(meta = (BindWidget))
	UImage* KillCharacter;

	UPROPERTY(meta = (BindWidget))
	UImage* KilledCharacter;
};
