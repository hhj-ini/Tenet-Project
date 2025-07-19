// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTMainMenuController.h"
#include "Kismet/GameplayStatics.h"
#include "Game/WTGameInstance.h"
#include "GameData/WTSaveInfo.h"
#include "UI/WTMainMenu.h"

AWTMainMenuController::AWTMainMenuController()
{
	static ConstructorHelpers::FClassFinder<UWTMainMenu> MainMenuWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_MainMenu.WBP_MainMenu_C"));
	if (MainMenuWidgetClassRef.Class)
	{
		WTMainMenuWidgetClass = MainMenuWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UUserWidget> MatchWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_Loading.WBP_Loading_C"));
	if (MatchWidgetClassRef.Class)
	{
		WTMatchLoadingWidgetClass = MatchWidgetClassRef.Class;
	}
}

void AWTMainMenuController::BeginPlay()
{
	if (!IsLocalController()) return;

	SetShowMouseCursor(true);

	if (UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
	{
		USaveGame* LoadedGame = UGameplayStatics::LoadGameFromSlot(TEXT("WTLocalSave"), 0);

		if (UWTSaveInfo* WTSave = Cast<UWTSaveInfo>(LoadedGame))
		{
			FText Name = WTSave->GetPlayerName();

			WTMainMenuWidget = CreateWidget<UWTMainMenu>(this, WTMainMenuWidgetClass);
			if (WTMainMenuWidget)
			{
				WTMainMenuWidget->SetPlayerName(Name);
				WTMainMenuWidget->AddToViewport();
			}
			
		}
		else
		{
			UGameplayStatics::OpenLevel(this, FName(TEXT("Tutorial")), true);
		}
	}
	

	Cast<UWTGameInstance>(GetGameInstance())->OnMatchSuccess.AddUObject(this, &AWTMainMenuController::ShowDecidedMapImage);
}

void AWTMainMenuController::ShowDecidedMapImage(const short InMapId)
{
	UE_LOG(LogTemp, Log, TEXT("Map ID : %d"), InMapId);
}
