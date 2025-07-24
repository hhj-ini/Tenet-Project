
// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTMainMenuController.h"
#include "Kismet/GameplayStatics.h"
#include "Game/WTGameInstance.h"
#include "GameData/WTSaveInfo.h"
#include "UI/WTMainMenu.h"
#include "UI/WTMatchingWaitingWidget.h"

AWTMainMenuController::AWTMainMenuController()
{
	static ConstructorHelpers::FClassFinder<UWTMainMenu> MainMenuWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_MainMenu.WBP_MainMenu_C"));
	if (MainMenuWidgetClassRef.Class)
	{
		WTMainMenuWidgetClass = MainMenuWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTMatchingWaitingWidget> MatchWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_Loading.WBP_Loading_C"));
	if (MatchWidgetClassRef.Class)
	{
		WTMatchLoadingWidgetClass = MatchWidgetClassRef.Class;
	}

    static ConstructorHelpers::FObjectFinder<USoundBase> SelectLevelSoundRef(TEXT("/Game/WTIIN/Sound/UI/Main/SelectLevel.SelectLevel"));
    if (SelectLevelSoundRef.Succeeded())
    {
        SelectLevelSound = SelectLevelSoundRef.Object;
    }

    static ConstructorHelpers::FObjectFinder<USoundBase> MatchingCompleteSoundRef(TEXT("/Game/WTIIN/Sound/UI/Main/MatchingComplete.MatchingComplete"));
    if (MatchingCompleteSoundRef.Succeeded())
    {
        MatchingCompleteSound = MatchingCompleteSoundRef.Object;
    }
}

void AWTMainMenuController::CreateMatchingWidget()
{
	WTMatchLoadingWidget = CreateWidget<UWTMatchingWaitingWidget>(this, WTMatchLoadingWidgetClass);
	if (WTMatchLoadingWidget)
	{
		UE_LOG(LogTemp, Log, TEXT("CreateMatcingWidget"));
		WTMatchLoadingWidget->AddToViewport();
		UWTGameInstance* WTGI = Cast<UWTGameInstance>(GetGameInstance());
		if (WTGI)
		{
			WTGI->SendMatchingPacket();
		}
	}
}

void AWTMainMenuController::BeginPlay()
{
    Super::BeginPlay();
    if (!IsLocalController()) return;

    SetShowMouseCursor(true);

    // 1) 세이브 유무 분기
    if (!UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
    {
        // 세이브 없으면 튜토리얼 레벨로 바로 이동
        UGameplayStatics::OpenLevel(this, FName(TEXT("Tutorial")), true);
        return;  // 이후 로직 실행 방지
    }

    // 2) 세이브 있을 때만 메인 메뉴 위젯 생성
    USaveGame* Loaded = UGameplayStatics::LoadGameFromSlot(TEXT("WTLocalSave"), 0);
    if (UWTSaveInfo* WTSave = Cast<UWTSaveInfo>(Loaded))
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
        // (예외) 파일이 손상되었거나 타입이 다르면 튜토리얼로
        UGameplayStatics::OpenLevel(this, FName(TEXT("Tutorial")), true);
        return;
    }

    // 3) 매칭 콜백은 메인 메뉴 UI 뒤에 등록
    Cast<UWTGameInstance>(GetGameInstance())
        ->OnMatchSuccess.AddUObject(this, &AWTMainMenuController::ShowDecidedMapImage);
}

void AWTMainMenuController::ShowDecidedMapImage(const short InMapId)
{
	UE_LOG(LogTemp, Log, TEXT("Map ID : %d"), InMapId);
	if (WTMatchLoadingWidget)
	{
		WTMatchLoadingWidget->OnMapDecide(InMapId);
	}
}

void AWTMainMenuController::PlaySelectLevelSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, SelectLevelSound);
    }
}

void AWTMainMenuController::PlayMatchingCompleteSound()
{
    if (IsLocalController())
    {
        UGameplayStatics::PlaySound2D(this, MatchingCompleteSound);
    }
}
