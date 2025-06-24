// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTTutorialController.h"
#include "UI/WTTutorialScript.h"
#include "Game/WTTutorialGamemode.h"

AWTTutorialController::AWTTutorialController()
{
	// 튜토리얼 스크립트 위젯 로드
	static ConstructorHelpers::FClassFinder<UWTTutorialScript> WidgetAsset(TEXT("/Game/WTIIN/UI/WBP_TutorialScript.WBP_TutorialScript_C"));
	if (WidgetAsset.Succeeded())
	{
		ScriptWidgetClass = WidgetAsset.Class;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("UWTTutorialScript WidgetAsset Load failed"));
	}

	bShowMouseCursor = true;
}

void AWTTutorialController::BeginPlay()
{
	Super::BeginPlay();

	AWTTutorialGamemode* GameMode = Cast<AWTTutorialGamemode>(GetWorld()->GetAuthGameMode());
	if (GameMode)
	{
		GameMode->SetPC(this);

		UE_LOG(LogTemp, Warning, TEXT("PC UniqueID: %u | Pointer: %p"), GetUniqueID(), this);
	}

	ScriptWidget = CreateWidget<UWTTutorialScript>(GetWorld(), ScriptWidgetClass);
	if (ScriptWidget)
	{
		ScriptWidget->AddToViewport();
		ScriptWidget->AddScript(ETutorialStatus::MoveForward);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("UWTTutorialScript WidgetAsset AddToViewport failed"));
	}

	if (ScriptWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("ScriptWidget InViewport: %d"), ScriptWidget->IsInViewport());
	}

	UE_LOG(LogTemp, Warning, TEXT("PC UniqueID: %u | Pointer: %p"), GetUniqueID(), this);
}
