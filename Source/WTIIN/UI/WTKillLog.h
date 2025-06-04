  // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WTEnum.h"
#include "WTKillLog.generated.h"

class UImage;
class UCanvasPanel;
/**
 * 
 */
UCLASS()
class WTIIN_API UWTKillLog : public UUserWidget
{
	GENERATED_BODY()
	
private:
	virtual void NativeConstruct() override;

public:
	// 블루팀이 킬하면 파란색 배경, 레드팀이 킬하면 붉은색 배경
	// True가 블루, false가 레드 
	void SetKillTeam(bool Team);

	// 킬한 캐릭터 이미지 변경
	void SetKillCharacterImage(ECharacterType Character);

	// 킬 당한 캐릭터 이미지 변경
	void SetKilledCharacterImage(ECharacterType Character);

	void AddKillLog();

	// 위로 한 칸 이동
	UFUNCTION(BlueprintCallable)
	void MoveOneSlot();
private:
	void PlayFadeOutAnimation();

	UTexture2D* LoadCharacterImage(ECharacterType Character);

	UFUNCTION()
	void OnKillLogFadeOutFinished();

	UFUNCTION()
	void OnKillLogMoveFinished();

private:
	FTimerHandle RemoveTimerHandle;

	uint8 CurrentSlot = 0;
	float CreatedTime = 0.f;

public:	
	uint8 bIsPlaying : 1 = false;	// 재생중임을 나타내는 flag

private:
	UPROPERTY(meta = (BindWidget))
	UImage* KillLogImage;

	UPROPERTY(meta = (BindWidget))
	UImage* KillCharacter;

	UPROPERTY(meta = (BindWidget))
	UImage* KilledCharacter;

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* RootPanel;

	// Animation Section
private:
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* FadeOut;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* FadeIn;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* MoveToSlot1;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* MoveToSlot2;
};
