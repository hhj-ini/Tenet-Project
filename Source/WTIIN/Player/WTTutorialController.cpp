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

		// 타이머를 멤버 핸들로 설정
		GetWorldTimerManager().SetTimer(
			LoadingHandle,
			this,
			&AWTTutorialController::OnLoadingFinished,
			3.0f,
			false
		);
	}

	RotateCamera();
}

void AWTTutorialController::OnLoadingFinished()
{
	if (!WTLoadingWidget) return;

	// 1) 로딩 위젯 종료
	WTLoadingWidget->WidgetEnd();
	WTLoadingWidget->RemoveFromParent(); // 필요시 제거

	// 2) 이전 스크립트 위젯이 남아 있으면 제거
	if (ScriptWidget)
	{
		ScriptWidget->RemoveFromParent();
		ScriptWidget = nullptr;
	}

	// 3) 새로 스크립트 위젯 생성 및 표시
	ScriptWidget = CreateWidget<UWTTutorialScript>(this, ScriptWidgetClass);
	if (ScriptWidget)
	{
		ScriptWidget->AddToViewport();

		// 저장된 게임이 있으면 MoveForward, 없으면 InputName
		const bool bHasSave = UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0);
		ScriptWidget->AddScript(
			bHasSave ? ETutorialStatus::MoveForward : ETutorialStatus::InputName
		);

		// 플레이어 입력 잠금
		SetControllerInput(false);
	}

	// 4) 컨트롤러용 UI들(예: 마우스 커서) 추가
	AddControllerToViewport();

	// 5) 타이머 핸들 클리어 (안정성)
	GetWorldTimerManager().ClearTimer(LoadingHandle);
}

void AWTTutorialController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// 혹시 남은 타이머가 있으면 제거
	GetWorldTimerManager().ClearTimer(LoadingHandle);

	// 남아있는 스크립트 위젯도 정리
	if (ScriptWidget)
	{
		ScriptWidget->RemoveFromParent();
		ScriptWidget = nullptr;
	}

	Super::EndPlay(EndPlayReason);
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