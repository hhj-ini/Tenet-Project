// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTTutorialController.h"
#include "UI/WTTutorialScript.h"
#include "WTEnum.h"
#include "Game/WTTutorialGamemode.h"
#include "Game/WTPlayerState.h"
#include "UI/WTLoadingBeforeIngame.h"
#include "Character/WTCharacterPlayer.h"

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
	
	if (WTLoadingWidget)
	{
		WTLoadingWidget->AddToViewport();
		FTimerHandle LoadingHandle;
		GetWorldTimerManager().SetTimer(LoadingHandle, FTimerDelegate::CreateLambda([this] {
			if (WTLoadingWidget)
			{
				WTLoadingWidget->WidgetEnd();

				ScriptWidget = CreateWidget<UWTTutorialScript>(this, ScriptWidgetClass);
				if (ScriptWidget)
				{
					ScriptWidget->AddToViewport();
					ScriptWidget->AddScript(ETutorialStatus::MoveForward);
					SetControllerInput(false);
				}
			}
			}), 3.0f, false);
	}

	AWTPlayerState* PS = GetPlayerState<AWTPlayerState>();
	if (PS)
	{
		UE_LOG(LogTemp, Warning, TEXT("Team: %d"), PS->GetTeam());
	}

	// RotateCamera();
	AddControllerToViewport();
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

void AWTTutorialController::RotateCamera()
{
	AWTCharacterPlayer* WTPlayer = Cast<AWTCharacterPlayer>(GetPawn());
	if (WTPlayer)
	{
		FRotator NewRotation = WTPlayer->GetActorRotation();
		NewRotation.Yaw = 180.f;
		WTPlayer->SetActorRotation(NewRotation);
		SetControlRotation(NewRotation);

		WTPlayer->SetCharacterControl(WTPlayer->CurrentCharacterControlType);
	}
}
