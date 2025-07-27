// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"
#include "Character/WTCharacterPlayer.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "Components/InputComponent.h"
#include "UI/WTAttackButton.h"
#include "UI/WTSkillButtonWidget.h"
#include "UI/WTMoveButtonWidget.h"
#include "UI/WTLoadingBeforeIngame.h"
#include "UI/WTSkillCooldownWidget.h"
#include "UI/WTTopBar.h"
#include "Components/CapsuleComponent.h"
#include "Components/CanvasPanelSlot.h" 
#include "Blueprint/UserWidget.h"
#include "Game/WTGameState.h"
#include "Interface/WTPlayerStateInterface.h"
#include "WTIIN.h"
#include "Net/UnrealNetwork.h"
#include "Game/WTGameInstance.h"
#include "GameFramework/PlayerState.h"
#include "Game/WTGameMode.h"
#include "UI/WTSelectCharacter.h"
#include "WTEnum.h"
#include "UI/WTKillLog.h"
#include "UI/WTBattleResult.h"
#include "Game/WTPlayerState.h"
#include "UI/WTReadyTimerWidget.h"
#include "Kismet/GameplayStatics.h"
#include "UI/WTScreenOverlayWidget.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UI/WTMatchingWaitingWidget.h"
#include "GameFramework/PlayerInput.h"
#include "Actor/WTBGMManager.h"
#include "UI/WTRespawnProgressBar.h"

AWTPlayerController::AWTPlayerController()
{
	static ConstructorHelpers::FClassFinder<UWTTopBar> TopBarWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_TopBar.WBP_TopBar_C"));
	if (TopBarWidgetClassRef.Class)
	{
		WTTopBarWidgetClass = TopBarWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTSelectCharacter> CharacterSelectorWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_SelectCharacter.WBP_SelectCharacter_C"));
	if (CharacterSelectorWidgetClassRef.Class)
	{
		WTSelectCharacterWidgetClass = CharacterSelectorWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTKillLog> KillLogWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_KillLog.WBP_KillLog_C"));
	if (KillLogWidgetClassRef.Class)
	{
		WTKillLogWidgetClass = KillLogWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTBattleResult> WidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_BattleResult.WBP_BattleResult_C"));
	if (WidgetClassRef.Class)
	{
		WTBattleResultWidgetClass = WidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTMatchingWaitingWidget> MatchWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_Loading.WBP_Loading_C"));
	if (MatchWidgetClassRef.Class)
	{
		WTMatchLoadingWidgetClass = MatchWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTReadyTimerWidget> ReadyTimerWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_ReadyTimer.WBP_ReadyTimer_C"));
	if (ReadyTimerWidgetClassRef.Class)
	{
		WTReadyTimerWidgetClass = ReadyTimerWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTScreenOverlayWidget> ScreenOverlayWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_OverlayWidget.WBP_OverlayWidget_C"));
	if (ScreenOverlayWidgetClassRef.Class)
	{
		WTScreenOverlayWidgetClass = ScreenOverlayWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTRespawnProgressBar> WTRespawnProgressBarClassRef(TEXT("/Game/WTIIN/UI/WBP_RespawnBar.WBP_RespawnBar_C"));
	if (WTRespawnProgressBarClassRef.Class)
	{
		WTRespawnProgressBarClass = WTRespawnProgressBarClassRef.Class;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("WARNING: WTRespawnProgressBarClass Invalid"));
	}

	WTKillLogWidgetArray.Init(nullptr, 3);	// 최대 슬롯 개수만큼 초기화
}

void AWTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		// Widget Binding
		WTTopBarWidget = CreateWidget<UWTTopBar>(this, WTTopBarWidgetClass);

		WTSelectCharacterWidget = CreateWidget<UWTSelectCharacter>(this, WTSelectCharacterWidgetClass);
		if (WTSelectCharacterWidget)
		{
			WTSelectCharacterWidget->AddToViewport();
			WTSelectCharacterWidget->OnSelectorRemovedDelegate.BindUObject(this, &AWTPlayerController::OnSelectorRemoved);
			WTSelectCharacterWidget->OnCharacterChangedDelegate.BindUObject(this, &AWTPlayerController::OnSelectedCharacterChanged);
			WTSelectCharacterWidget->OnCharacterConfirmedDelegate.BindUObject(this, &AWTPlayerController::OnCharacterConfirmed);
		}
		
		if (WTLoadingWidget)
		{
			WTLoadingWidget->AddToViewport();	
#if WITH_EDITOR
			FTimerHandle LoadingHandle;
			GetWorldTimerManager().SetTimer(LoadingHandle, FTimerDelegate::CreateLambda([this] {
				if (WTLoadingWidget)
				{
					WTLoadingWidget->WidgetEnd();
				}
			}), 3.0f, false);
			// 에디터에서는 3초 뒤에 로딩 위젯 종료.
#endif
		}

		for (uint8 i = 0; i < WTKillLogWidgetArray.Num(); ++i)
		{
			UWTKillLog* KillLogWidget = CreateWidget<UWTKillLog>(this, WTKillLogWidgetClass);
			if (KillLogWidget)
			{
				WTKillLogWidgetArray[i] = KillLogWidget;
				UE_LOG(LogWTNetwork, Log, TEXT("Killlog Binding"));
			}
		}

		WTScreenOverlayWidget = CreateWidget<UWTScreenOverlayWidget>(this, WTScreenOverlayWidgetClass);

		// BGMManger 스폰
		AWTBGMManager* BGMManager = GetWorld()->SpawnActor<AWTBGMManager>(AWTBGMManager::StaticClass(), FTransform::Identity);
		if (BGMManager)
		{
			UE_LOG(LogTemp, Warning, TEXT("BGMManager Spawned"));
		}
	}

	//======== 캐릭터 & 팀 선택 =========//
	DesiredCharacterIndex = 1;

	// 입력 바인딩 추가 (키보드 입력은 InputComponent를 통해)
	if (InputComponent)
	{
		InputComponent->BindKey(EKeys::One, IE_Pressed, this, &AWTPlayerController::OnSelectCharacter1);
		InputComponent->BindKey(EKeys::Two, IE_Pressed, this, &AWTPlayerController::OnSelectCharacter2);
		InputComponent->BindKey(EKeys::Three, IE_Pressed, this, &AWTPlayerController::OnSelectCharacter3);
		InputComponent->BindKey(EKeys::Four, IE_Pressed, this, &AWTPlayerController::OnSelectCharacter4);
		InputComponent->BindKey(EKeys::Five, IE_Pressed, this, &AWTPlayerController::OnSelectCharacter5);
		InputComponent->BindKey(EKeys::Six, IE_Pressed, this, &AWTPlayerController::OnSelectCharacter6);
		InputComponent->BindKey(EKeys::Seven, IE_Pressed, this, &AWTPlayerController::OnSelectCharacter7);
		// 팀 전환 (T키)
		InputComponent->BindKey(EKeys::T, IE_Pressed, this, &AWTPlayerController::OnToggleTeam);
	}
	
	// 플레이 시간이 흐르기 전까지 입력 무시
	SetAttackWidgetInput(false);
	SetSkillWidgetInput(false);
	SetMoveWidgetInput(false);

}

void AWTPlayerController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);

	GetPawn()->EnableInput(this);
}

//========================================================================================================================
// Character & Team Selection Logic
//========================================================================================================================

void AWTPlayerController::OnSelectCharacter1() { 
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	ServerRPCChangeSelection(1, WTPlayerState->GetTeam());
	GetPawn()->DisableInput(this);
}

void AWTPlayerController::OnSelectCharacter2() { 
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	ServerRPCChangeSelection(2, WTPlayerState->GetTeam()); 
	GetPawn()->DisableInput(this);
}

void AWTPlayerController::OnSelectCharacter3() { 
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	ServerRPCChangeSelection(3, WTPlayerState->GetTeam()); 
	GetPawn()->DisableInput(this);
}

void AWTPlayerController::OnSelectCharacter4() { 
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	ServerRPCChangeSelection(4, WTPlayerState->GetTeam()); 
	GetPawn()->DisableInput(this);
}

void AWTPlayerController::OnSelectCharacter5() { 
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	ServerRPCChangeSelection(5, WTPlayerState->GetTeam()); 
	GetPawn()->DisableInput(this);
}

void AWTPlayerController::OnSelectCharacter6() { 
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	ServerRPCChangeSelection(6, WTPlayerState->GetTeam()); 
	GetPawn()->DisableInput(this);
}

void AWTPlayerController::OnSelectCharacter7() { 
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	ServerRPCChangeSelection(7, WTPlayerState->GetTeam()); 
	GetPawn()->DisableInput(this);
}

void AWTPlayerController::OnToggleTeam()
{
	// 토글 방식
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	uint8 NewTeam = ~(WTPlayerState->GetTeam());
	//GetPawn()->DisableInput(this);
	UE_LOG(LogTemp, Log, TEXT("DesiredCharacterIndex = %d"), DesiredCharacterIndex);
	ServerRPCChangeSelection(DesiredCharacterIndex, NewTeam);
}

void AWTPlayerController::ShowResultWidget(bool InResult)
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
	
	if (WTTopBarWidget)
	{
		WTTopBarWidget->RemoveFromParent();
		WTTopBarWidget = nullptr;
	}

	for (TObjectPtr<UWTKillLog>& Widget : WTKillLogWidgetArray)
	{
		if (Widget)
		{
			Widget->RemoveFromParent();
			Widget = nullptr;
		}
	}

	if (WTBattleResultWidget)
	{
		AWTPlayerState* WTPS = GetPlayerState<AWTPlayerState>();
		WTBattleResultWidget->AddToViewport(3);

		WTBattleResultWidget->SetCharacterArray(WTPS->GetTeamCharPairMap());
		WTBattleResultWidget->SetBattleResult(InResult);

		WTBattleResultWidget->OnNextButtonClickDelegate.BindUObject(this, &AWTPlayerController::BattleResultOnClickNextButton);
		WTBattleResultWidget->OnReplayButtonClickDelegate.BindUObject(this, &AWTPlayerController::BattleResultOnClickReplayButton);
	}
}

void AWTPlayerController::GameOverWidget()
{
	PlayerInput->FlushPressedKeys();
	FSlateApplication::Get().ReleaseAllPointerCapture();

	SetControllerInput(false);
	AttackButtonWidget->SetVisibility(ESlateVisibility::Hidden);
	SkillButtonWidget->SetVisibility(ESlateVisibility::Hidden);
	MoveButtonWidget->SetVisibility(ESlateVisibility::Hidden);

	WTTopBarWidget->PlayAnimation(WTTopBarWidget->GameOver);
	PlayGameOverSound();
	ACharacter* MyChar = GetCharacter();
	MyChar->DisableInput(this);
	MyChar->GetCharacterMovement()->StopMovementImmediately();

	EarlyRemoveRespawnProgressBar();
	
	if (WTScreenOverlayWidget)
	{
		FTimerHandle WidgetHandle;
		GetWorldTimerManager().SetTimer(WidgetHandle, FTimerDelegate::CreateLambda([this](){
			if (WTScreenOverlayWidget)
			{
				WTScreenOverlayWidget->SetStateText(FText::FromString(TEXT("게임 종료!")));
				WTScreenOverlayWidget->SetVisibility(ESlateVisibility::Visible);
				WTScreenOverlayWidget->AddToViewport(2);

				AWTGameState* WTGS = Cast<AWTGameState>(GetWorld()->GetGameState());
				AWTPlayerState* WTPS = GetPlayerState<AWTPlayerState>();
				uint8 MyTeam = WTPS->GetTeam();
				bool PersonalResult = WTGS->GetGameResult(MyTeam);
				ShowResultWidget(PersonalResult);
			}
			}), 1.5f, false);

	}
}

void AWTPlayerController::BattleResultOnClickNextButton()
{	// 결과 위젯에서 "다음" 버튼을 클릭했을 때
	WTLoadingWidget = CreateWidget<UWTLoadingBeforeIngame>(this, WTLoadingWidgetClass);
	if (WTLoadingWidget)
	{
		WTLoadingWidget->AddToViewport(2);
		WTLoadingWidget->PlayAnimation(WTLoadingWidget->FadeOut);
	}
}

void AWTPlayerController::BattleResultOnClickReplayButton()
{   // 결과 위젯에서 "빠른 플레이" 버튼을 클릭했을 때
	UWTGameInstance* WTGI = Cast<UWTGameInstance>(GetGameInstance());
	if (WTGI)
	{
		WTGI->SendLogin();
		WTGI->SendMatchingPacket();

		// 매칭 위젯
		WTMatchLoadingWidget = CreateWidget<UWTMatchingWaitingWidget>(this, WTMatchLoadingWidgetClass);
		if (WTMatchLoadingWidget)
		{
			Cast<UWTGameInstance>(GetGameInstance())
				->OnMatchSuccess.AddUObject(this, &AWTPlayerController::ShowDecidedMapImage);
			WTMatchLoadingWidget->AddToViewport(4);
		}
	}
}

void AWTPlayerController::ShowDecidedMapImage(const short InMapId)
{
	if (WTMatchLoadingWidget)
	{
		WTMatchLoadingWidget->OnMapDecide(InMapId);
	}
}

void AWTPlayerController::AddRespawnProgressBar()
{
	if (WTRespawnProgressBarClass)
	{
		if (!WTRespawnProgressBar)
		{
			WTRespawnProgressBar = CreateWidget<UWTRespawnProgressBar>(this, WTRespawnProgressBarClass);
		}
		
		if (WTRespawnProgressBar)
		{
			WTRespawnProgressBar->AddToViewport(4);
			UE_LOG(LogTemp, Warning, TEXT("WTRespawnProgressBar Spawned"));
		}
	}
}

void AWTPlayerController::EarlyRemoveRespawnProgressBar()
{
	if (WTRespawnProgressBar)
	{
		WTRespawnProgressBar->StopAllAnimations();
		WTRespawnProgressBar->RemoveFromParent();
	}
}

void AWTPlayerController::ServerRPCChangeSelection_Implementation(int32 NewCharacterIndex, uint8 NewTeam)
{
	// RPC
	UE_LOG(LogTemp, Warning, TEXT("ServerChangeSelection called with NewCharacterIndex: %d, NewTeam: %d"), NewCharacterIndex, NewTeam);

	// 업데이트된 값 저장 (검증 가능)
	DesiredCharacterIndex = FMath::Clamp(NewCharacterIndex, 1, 7);

	// 디버깅용이기 때문에 단순화함.
	if (AGameModeBase* GM = GetWorld()->GetAuthGameMode())
	{
		APlayerState* NewState = GetPawn()->GetPlayerState<APlayerState>();

		IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(NewState);
		WTPlayerState->SetTeam(NewTeam);

		GM->RestartPlayer(this);
	}
}

//========================================================================================================================
// Timer Button Logic
//========================================================================================================================

void AWTPlayerController::ChangeTimerText(float RemainingTime)
{
	float NewTime = RemainingTime;

	//UE_LOG(LogTemp, Log, TEXT("%s - %f"), TEXT("ChangeTimerText"), NewTime);

	if (WTTopBarWidget)
	{
		WTTopBarWidget->SetTimerText(WTTopBarWidget->CreateTimerText(NewTime));
		if (NewTime <= 60.0f)
		{
			WTTopBarWidget->SetTimerTextColor(FLinearColor::Red);
		}

		if (NewTime <= 0.f)
		{
			GameOverWidget();
		}
	}
	else
	{
		//UE_LOG(LogTemp, Log, TEXT("%s - %s"), TEXT("WTTopBarWidget is Null"), Log_GetLocalRole );
	}
}

void AWTPlayerController::UpdateTeamScore(uint8 InNewScore, uint8 InTeamInfo)
{
	if (WTTopBarWidget)
	{
		WTTopBarWidget->SetTeamScore(InNewScore, InTeamInfo);
	}
}

void AWTPlayerController::SetTopBarImage()
{
	if (WTTopBarWidget)
	{
		AWTPlayerState* WTPS = GetPlayerState<AWTPlayerState>();
		if (!WTPS)
		{
			return;
		}
		WTTopBarWidget->SetCharacterImage(WTPS->GetTeamCharNickMap());
		UE_LOG(LogTemp, Log, TEXT("SetTopBarImage()"));
	}
}

void AWTPlayerController::OnSelectorRemoved()
{
	if (!IsLocalController())
	{
		return;
	}
	
	SetTopBarImage();

	if (AttackButtonWidget)
	{
		AttackButtonWidget->AddToViewport(1);
	}

	if (MoveButtonWidget)
	{
		MoveButtonWidget->AddToViewport(1);
	}

	if (SkillButtonWidget)
	{
		SkillButtonWidget->AddToViewport(1);

		// HUD 내에 배치된 SkillButtonWidget에서 Cooldown 위젯 참조를 얻어 캐릭터에 전달
		UWTSkillCooldownWidget* CooldownWidget = SkillButtonWidget->GetSkillCooldownWidget();
		APawn* PlayerPawn = GetPawn();
		if (PlayerPawn)
		{
			AWTCharacterBase* PlayCharacter = Cast<AWTCharacterBase>(PlayerPawn);
			if (PlayCharacter && CooldownWidget)
			{
				PlayCharacter->SetSkillCooldownWidget(CooldownWidget);
			}
		}
	}

	for (uint8 i = 0; i < WTKillLogWidgetArray.Num(); ++i)
	{
		if (WTKillLogWidgetArray[i] == nullptr)
		{
			UE_LOG(LogWTNetwork, Log, TEXT("KillLogWidget is Nullptr"));
			continue;
		}

		if (WTKillLogWidgetArray[i])
		{
			WTKillLogWidgetArray[i]->AddToViewport(1);
		}
	}

	WTReadyTimerWidget = CreateWidget<UWTReadyTimerWidget>(this, WTReadyTimerWidgetClass);
	if (WTReadyTimerWidget)
	{
		WTReadyTimerWidget->AddToViewport(1);
		WTReadyTimerWidget->PlayAnimation(WTReadyTimerWidget->Ready);
	}

	FTimerHandle StartTimer;
	GetWorldTimerManager().SetTimer(StartTimer, FTimerDelegate::CreateLambda([this]
		{
			SetAttackWidgetInput(true);
			SetSkillWidgetInput(true);
			SetMoveWidgetInput(true);
			if (WTTopBarWidget)
			{
				WTTopBarWidget->AddToViewport(1);
			}

			if (WTSelectCharacterWidget)
			{
				WTSelectCharacterWidget->RemoveFromParent();
				WTSelectCharacterWidget = nullptr;
			}
			WTScreenOverlayWidget->SetVisibility(ESlateVisibility::Hidden);
		}), 3.0f, false);


	WTBattleResultWidget = CreateWidget<UWTBattleResult>(this, WTBattleResultWidgetClass);	// 미리 생성
}

void AWTPlayerController::OnSelectedCharacterChanged(const ECharacterType& InCharacterType)
{	// 로컬에서 캐릭터 선택 위젯에서 캐릭터 버튼 클릭시에 호출되는 델리게이트 함수.
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	
	ServerRPCCharacterChangeRequest(InCharacterType);
}

void AWTPlayerController::OnCharacterConfirmed()
{	// 캐릭터 선택 후, 완료버튼 눌러서 캐릭터 확정하기.
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	IWTPlayerStateInterface* WTPS = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	if (WTPS)
	{
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
		if (!(ECharacterType::None == WTPS->GetCharacterType()))
		{
			ServerRPCCharacterConfirmed();
		}
	}
	
	if (WTLoadingWidget)
	{
		WTLoadingWidget = nullptr;
	}
}

void AWTPlayerController::SetCharacterSelectButton(uint8 InButtonState, AWTPlayerState* InWTPlayerState)
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	// 다른 캐릭터가 위젯에서 캐릭터 변경시에
	if (InWTPlayerState)
	{
		FText Name = FText::FromString(InWTPlayerState->GetPlayerName());
		WTSelectCharacterWidget->SetButtonState(InButtonState, Name);
	}
}

void AWTPlayerController::UpdateSelectCharacterRemainingTime(float InNewTime)
{
	if (WTSelectCharacterWidget)
	{
		if (InNewTime < 0.1f)
		{
			WTScreenOverlayWidget->SetStateText(FText::FromString(TEXT("캐릭터 선택 완료!")));
			WTScreenOverlayWidget->AddToViewport();
		}

		WTSelectCharacterWidget->UpdateTimerText(InNewTime);
	}
}

void AWTPlayerController::UpdateSelectCharacterConfirmedImage(APlayerState* InChangedConfirmFlagPlayerState)
{	// 완료버튼 눌렀을 때 캐릭터 선택 버튼 업데이트
	if (WTSelectCharacterWidget)
	{
		IWTPlayerStateInterface* WTPS = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
		IWTPlayerStateInterface* InWTPS = Cast<IWTPlayerStateInterface>(InChangedConfirmFlagPlayerState);

		if (WTPS && InWTPS) // null 체크 추가
		{
			if (WTPS->GetTeam() == InWTPS->GetTeam())
			{
				WTSelectCharacterWidget->ChangeAllyCharacterImage(InWTPS->GetPlayerIndex(), InWTPS->GetCharacterType());
			}
			else
			{
				WTSelectCharacterWidget->ChangeEmemyCharacterImage(InWTPS->GetPlayerIndex());
			}
			UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("UpdateSelectCharacterConfirmedImage: WTPS or InWTPS is null."));
		}
	}
}

void AWTPlayerController::ServerRPCCharacterChangeRequest_Implementation(const ECharacterType& InCharacterType)
{	// 서버에 로컬에서 선택한 캐릭터 정보 전달.
	AWTGameMode* WTGM = GetWorld()->GetAuthGameMode<AWTGameMode>();
	if (!WTGM)
	{
		return;
	}
	
	if (WTGM->TryChangeCharacter(this, InCharacterType))
	{
		UE_LOG(LogTemp, Log, TEXT("%s - Possible"), Log_GetFuncName);
	}
}

void AWTPlayerController::ServerRPCCharacterConfirmed_Implementation()
{
	IWTPlayerStateInterface* WTPS = Cast<IWTPlayerStateInterface>(GetPlayerState<APlayerState>());
	if (WTPS)
	{
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
		if (!(ECharacterType::None == WTPS->GetCharacterType()))
		{
			WTPS->SetCharacterConfirmedFlag();
		}
	}
}

void AWTPlayerController::ClientRPCButtonState_Implementation(uint8 InNewState, AWTPlayerState* InWTPlayerState)
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);

	SetCharacterSelectButton(InNewState, InWTPlayerState);
}

//========================================================================================================================
// Killog Section
//========================================================================================================================

void AWTPlayerController::ClientRPCKillLogUpdate_Implementation(APlayerState* InkillerPlayerState, APlayerState* InDeadPlayerState)
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
	IWTPlayerStateInterface* KillerWTPS = Cast<IWTPlayerStateInterface>(InkillerPlayerState);
	IWTPlayerStateInterface* DeadWTPS = Cast<IWTPlayerStateInterface>(InDeadPlayerState);


	for (uint8 i = 0; i < WTKillLogWidgetArray.Num(); ++i)
	{
		if (!WTKillLogWidgetArray[i])
		{
			UE_LOG(LogWTNetwork, Log, TEXT("Array Num : %d Is Null"), i);
			return;
		}

		if (WTKillLogWidgetArray[i]->bIsPlaying)
		{
			WTKillLogWidgetArray[i]->MoveOneSlot();
		}
	}

	for (uint8 i = 0; i < WTKillLogWidgetArray.Num(); ++i)
	{
		if (!WTKillLogWidgetArray[i])
		{
			UE_LOG(LogWTNetwork, Log, TEXT("Array Num : %d Is Null"), i);
			return;
		}

		if (!WTKillLogWidgetArray[i]->bIsPlaying)
		{
			WTKillLogWidgetArray[i]->SetKillTeam(static_cast<bool>(KillerWTPS->GetTeam()));
			WTKillLogWidgetArray[i]->SetKillCharacterImage(KillerWTPS->GetCharacterType());
			WTKillLogWidgetArray[i]->SetKilledCharacterImage(DeadWTPS->GetCharacterType());
			WTKillLogWidgetArray[i]->AddKillLog();
			break;
		}
	}
}
