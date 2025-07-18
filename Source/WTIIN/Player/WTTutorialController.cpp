// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTTutorialController.h"
#include "UI/WTTutorialScript.h"
#include "WTEnum.h"
#include "Game/WTTutorialGamemode.h"
#include "UI/WTLoadingBeforeIngame.h"
#include "Kismet/GameplayStatics.h"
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
		WTLoadingWidget->AddToViewport(1);
		FTimerHandle LoadingHandle;
		GetWorldTimerManager().SetTimer(LoadingHandle, FTimerDelegate::CreateLambda([this] {
			if (WTLoadingWidget)
			{
				WTLoadingWidget->WidgetEnd();

				ScriptWidget = CreateWidget<UWTTutorialScript>(this, ScriptWidgetClass);
				if (ScriptWidget)
				{
					ScriptWidget->AddToViewport();
					// Save 파일이 있을 때
					if (UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
					{
						ScriptWidget->AddScript(ETutorialStatus::MoveForward);
					}
					// Save 파일이 없을 때
					else 
					{
						ScriptWidget->AddScript(ETutorialStatus::InputName);
					}
					SetControllerInput(false);

				}

				AddControllerToViewport();
			}
			}), 3.0f, false);
	}
	RotateCamera();
}

void AWTTutorialController::ChangeStatus(ETutorialStatus Status)
{
	if (!IsLocalController()) return;

	if (ScriptWidget)
	{
		if (ScriptWidget->IsInViewport()) ScriptWidget->RemoveFromParent();

		ScriptWidget->AddScript(Status);
		ScriptWidget->AddToViewport();
		UE_LOG(LogTemp, Warning, TEXT("AWTTutorialController::ChangeStatus -- Script Added and Script Widget added to viewport"));

		if (ScriptWidget->IsInViewport())
		{
			UE_LOG(LogTemp, Warning, TEXT("Widget 'ScriptWidget' is currently IN the Viewport."));
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Widget 'ScriptWidget' is currently NOT in the Viewport."));
		}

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
		WTPlayer->SetInvertInput(true);
		WTPlayer->SetCharacterControl(WTPlayer->CurrentCharacterControlType);
	}
}