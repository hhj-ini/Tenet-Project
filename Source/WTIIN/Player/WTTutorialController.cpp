// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTTutorialController.h"
#include "UI/WTTutorialScript.h"
#include "WTEnum.h"
#include "Game/WTTutorialGamemode.h"
#include "UI/WTLoadingBeforeIngame.h"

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
	if (!IsLocalController()) return;

	ScriptWidget = CreateWidget<UWTTutorialScript>(this, ScriptWidgetClass);
	if (ScriptWidget)
	{
		ScriptWidget->AddToViewport();
		ScriptWidget->AddScript(ETutorialStatus::MoveForward);
		SetControllerInput(false);
	}

	AddControllerToViewport();

	WTLoadingWidget = CreateWidget<UWTLoadingBeforeIngame>(this, WTLoadingWidgetClass);
	if (WTLoadingWidget)
	{
		WTLoadingWidget->AddToViewport();
		FTimerHandle LoadingHandle;
		GetWorldTimerManager().SetTimer(LoadingHandle, FTimerDelegate::CreateLambda([this] {
			if (WTLoadingWidget)
			{
				WTLoadingWidget->WidgetEnd();
			}
			}), 3.0f, false);
	}
}

void AWTTutorialController::ChangeStatus(ETutorialStatus Status)
{
	if (!IsLocalController()) return;

	if (ScriptWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("AWTTutorialController::ChangeStatus -- Next Script"));

		ScriptWidget->AddScript(Status);
		ScriptWidget->AddToViewport();
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("AWTTutorialController::ChangeStatus -- Invalid Widget"));
	}
}

void AWTTutorialController::ClientChangeStatus_Implementation(ETutorialStatus Status)
{
	ChangeStatus(Status);
}
