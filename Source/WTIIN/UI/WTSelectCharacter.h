// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTUserWidget.h"
#include "WTEnum.h"
#include "WTSelectCharacter.generated.h"

class UButton;
class UImage;
class Texture2D;
class UBorder;
class UCanvasPanel;
class UTextBlock;

DECLARE_DELEGATE(FOnCharacterSelectorRemoved);
DECLARE_DELEGATE_OneParam(FOnSelectedCharacterChanged, const ECharacterType& /*SelectedCharacter*/);
DECLARE_DELEGATE(FOnCharacterConfirmed);

USTRUCT(BlueprintType)
struct FCharacterTextureSet
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* UnselectetdTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* SelectedTexture;

	FCharacterTextureSet()
		: UnselectetdTexture(nullptr)
		, SelectedTexture(nullptr)
	{ }
};

/**
 * 
 */
UCLASS()
class WTIIN_API UWTSelectCharacter : public UWTUserWidget
{
	GENERATED_BODY()
	
public:
	ECharacterType GetSelectedCharacter() const { return SelectedCharacter; }

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	
private:
	UPROPERTY()
	TMap<ECharacterType, FCharacterTextureSet> CharacterOverlayMap;

	ECharacterType SelectedCharacter;

private:
	void EnableAllButtons();

public:
	// 팀 초상화 이미지 바꾸기 (인덱스 1, 2, 3)
	void ChangeAllyCharacterImage(int Index, ECharacterType Character);
	// 적팀 초상화 선택완료 상태로 변경 (인덱스 1, 2, 3)
	void ChangeEmemyCharacterImage(int Index);
	void UpdateTimerText(float InNewTime);
	// 버튼 선택 상태 바꾸기
	void ChangeButtonOverlayImage(ECharacterType Character, EButtonStatus Status);

private:
	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;

private:
	// 타이머
	UPROPERTY(meta = (BindWidget))
	UTextBlock* TimerText;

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

	// Nickname Section
	UPROPERTY(meta = (BindWidget))
	UTextBlock* DescentSeletorName;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* RicoSeletorName;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* MadSeletorName;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* SleySeletorName;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* SigSeletorName;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* TabiSeletorName;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ForceSeletorName;

	// Overlay Image (선택 표시)
	UPROPERTY(meta = (BindWidget))
	UImage* DescentOverlayImage;

	UPROPERTY(meta = (BindWidget))
	UImage* RicoOverlayImage;
	
	UPROPERTY(meta = (BindWidget))
	UImage* MadOverlayImage;

	UPROPERTY(meta = (BindWidget))
	UImage* SleyOverlayImage;

	UPROPERTY(meta = (BindWidget))
	UImage* SigOverlayImage;

	UPROPERTY(meta = (BindWidget))
	UImage* TabiOverlayImage;

	UPROPERTY(meta = (BindWidget))
	UImage* ForceOverlayImage;

	// 선택 완료 버튼
	UPROPERTY(meta = (BindWidget))
	UButton* CompleteButton;

	// 아군 팀 초상화
	UPROPERTY(meta = (BindWidget))
	UImage* AllySelectedCharImg1;

	UPROPERTY(meta = (BindWidget))
	UImage* AllySelectedCharImg2;

	UPROPERTY(meta = (BindWidget))
	UImage* AllySelectedCharImg3;

// Topbar Section
private:
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* AllyCharacterBox;

	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* EnemyCharacterBox;

	UPROPERTY(meta = (BindWidget))
	UBorder* TimerBorder;

public:
	void SetTopBarVisibility(ESlateVisibility InVisibility);

	// Anim Section
private:
	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* Ally1Selected;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* Ally2Selected;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* Ally3Selected;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* Enemy1Selected;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* Enemy2Selected;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* Enemy3Selected;

	UPROPERTY(meta = (BindWidgetAnim), Transient)
	UWidgetAnimation* NoticeNotSelectChar;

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

	UTexture2D* SelectedOverlayImage;
	UTexture2D* ReadyOverlayImage;

// Server Sync
public:
	UFUNCTION()
	void SetButtonState(uint8 InButtonState, FText InName);

	UFUNCTION()
	void ChangeButtonState(uint8 InCharacterType, FText InName);

private:
	uint8 CurrentButtonState;
// Delegate Section
public: 
	FOnCharacterSelectorRemoved	OnSelectorRemovedDelegate;		// 현재 위젯이 사라질 때 execute
	FOnSelectedCharacterChanged OnCharacterChangedDelegate;		// 선택한 캐릭터가 변경될 시에 execute
	FOnCharacterConfirmed OnCharacterConfirmedDelegate;			// 캐릭터 선택 후 완료버튼 누를 시에 execute
};
