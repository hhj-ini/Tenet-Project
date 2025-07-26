// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTEnum.h"
#include "WTUserWidget.h"
#include "WTMainMenu.generated.h"

class UButton;
class UImage;
class UTextBlock;
class AWTCharacterPreviewActor;
/**
 * 
 */
UCLASS()
class WTIIN_API UWTMainMenu : public UWTUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

private:
	AWTCharacterPreviewActor* PreviewActor;

	TArray<FText> GetScriptsForType(ECharacterType CharacterType);

// Change Level Section
private:
	FName LevelPath;

private:
	UFUNCTION()
	void OnTutorialButtonClicked();

	UFUNCTION()
	void OnPracticeButtonClicked();

	UFUNCTION()
	void OnPlayButtonClicked();

	UFUNCTION()
	void OnTextBoxButtonClicked();

	UFUNCTION()
	void OnNicknameEditButtonClicked();

	UFUNCTION()
	void OnInputWidgetClosed();

private:
	UPROPERTY(meta = (BindWidget))
	UButton* TutorialButton;

	UPROPERTY(meta = (BindWidget))
	UButton* PracticeButton;

	UPROPERTY(meta = (BindWidget))
	UButton* PlayButton;

	UPROPERTY(meta = (BindWidget))
	UButton* TextBoxButton;

	UPROPERTY(meta = (BindWidget))
	UImage* CharacterImage;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ScriptText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* CharacterNameText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* PlayerNameText;

	UPROPERTY(meta = (BindWidget))
	UButton* NicknameEditButton;

public:
	UFUNCTION(BlueprintCallable)
	void SetPlayerName(FText Name);
	void UpdatePlayerName();

private:
	ECharacterType GetRandomCharacterType();
	void InitPreviewActor();
	void SetScriptText();
	FText GetRandomScript(ECharacterType CharacterType);
	FText GetCharacterName();

	virtual void OnFadeOutWidgetFinished() override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTInput> InputWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTInput> InputWidget;
};
