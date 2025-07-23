// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPracticeController.h"
#include "UI/WTPracticeMode.h"
#include "Character/WTCharacterPlayer.h"
#include "UI/WTLoadingBeforeIngame.h"
#include "UI/WTSelectCharacter.h"
#include "Game/WTPracticeGamemode.h"
#include "Kismet/GameplayStatics.h"


AWTPracticeController::AWTPracticeController()
{
	static ConstructorHelpers::FClassFinder<UWTPracticeMode> PracticeWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_PracticeMode.WBP_PracticeMode_C"));
	if (PracticeWidgetClassRef.Succeeded())
	{
		PracticeWidgetClass = PracticeWidgetClassRef.Class;
	}
	
	static ConstructorHelpers::FClassFinder<UWTSelectCharacter> SelectCharacterWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_SelectCharacter.WBP_SelectCharacter_C"));
	if (SelectCharacterWidgetClassRef.Succeeded())
	{
		SelectCharacterClass = SelectCharacterWidgetClassRef.Class;
	}

	bShowMouseCursor = true;
}

void AWTPracticeController::BeginPlay()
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
				AddPracticeWidgetToViewport();
				AddControllerToViewport();
			}
			}), 3.0f, false);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid WTLoadingWidget"));
	}
	RotateCamera();
}

void AWTPracticeController::AddPracticeWidgetToViewport()
{
	if (PracticeWidgetClass)
	{
		PracticeWidget = CreateWidget<UWTPracticeMode>(this, PracticeWidgetClass);

		if (PracticeWidget)
		{
			PracticeWidget->AddToViewport();
		}
	}

}

void AWTPracticeController::AddSelectCharacterWidgetToViewport()
{
	if (SelectCharacterClass)
	{
		SelectCharacterWidget = CreateWidget<UWTSelectCharacter>(this, SelectCharacterClass);

		if (SelectCharacterWidget)
		{
			SelectCharacterWidget->AddToViewport();
			SelectCharacterWidget->SetPracticeMode();
			UE_LOG(LogTemp, Warning, TEXT("SelectCharacterWidget->AddToViewport();"));

			SelectCharacterWidget->OnCharacterConfirmedDelegate.BindUObject(this, &AWTPracticeController::OnSelectWidgetConfirmed);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("AWTPracticeController::AddSelectCharacterWidgetToViewport() - Invalid SelectCharacterWidget"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("AWTPracticeController::AddSelectCharacterWidgetToViewport() - Invalid SelectCharacterClass"));
	}
}

void AWTPracticeController::OnSelectWidgetConfirmed()
{
	AWTPracticeGamemode* WTGM = Cast<AWTPracticeGamemode>(UGameplayStatics::GetGameMode(GetWorld()));
	if (WTGM)
	{
		WTGM->ChangeCharacter(SelectCharacterWidget->GetSelectedCharacter());
		SelectCharacterWidget->RemoveFromParent();
	}
}

void AWTPracticeController::RotateCamera()
{
	AWTCharacterPlayer* WTPlayer = Cast<AWTCharacterPlayer>(GetPawn());
	if (WTPlayer)
	{
		WTPlayer->SetInvertInput(true);
		WTPlayer->SetCharacterControl(WTPlayer->CurrentCharacterControlType);
	}
}
