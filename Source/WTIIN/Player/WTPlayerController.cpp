// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"
#include "Character/WTCharacterPlayer.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "ActorIndicator/WTSkillRangeIndicator.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "UI/WTAttackButton.h"
#include "UI/WTSkillButtonWidget.h"
#include "UI/WTSkillCooldownWidget.h"
#include "UI/WTMoveButtonWidget.h"
#include "UI/WTTopBar.h"
#include "Components/CapsuleComponent.h"
#include "Components/CanvasPanelSlot.h" 
#include "Blueprint/UserWidget.h"
#include "Game/WTGameState.h"
#include "Interface/WTPlayerStateInterface.h"
#include "WTIIN.h"
#include "Kismet/KismetMathLibrary.h"
#include "Net/UnrealNetwork.h"
#include "Game/WTGameInstance.h"
#include "GameFramework/PlayerState.h"
#include "Game/WTGameMode.h"
#include "UI/WTSelectCharacter.h"
#include "UI/WTLoadingBeforeIngame.h"
#include "WTEnum.h"
#include "UI/WTKillLog.h"
#include "UI/WTBattleResult.h"
#include "Game/WTPlayerState.h"
#include "UI/WTReadyTimerWidget.h"

AWTPlayerController::AWTPlayerController()
{
	static ConstructorHelpers::FClassFinder<UWTTopBar> TopBarWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_TopBar.WBP_TopBar_C"));
	if (TopBarWidgetClassRef.Class)
	{
		WTTopBarWidgetClass = TopBarWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTAttackButton> AttackButtonWidgetRef(TEXT("/Game/WTIIN/UI/WBP_AttackButton.WBP_AttackButton_C"));
	if (AttackButtonWidgetRef.Class)
	{
		AttackButtonClass = AttackButtonWidgetRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTSkillButtonWidget> SkillButtonWidgetRef(TEXT("/Game/WTIIN/UI/WBP_SkillButton.WBP_SkillButton_C"));
	if (SkillButtonWidgetRef.Class)
	{
		SkillButtonClass = SkillButtonWidgetRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTMoveButtonWidget> MoveButtonWidgetRef(TEXT("/Game/WTIIN/UI/WBP_MoveButton.WBP_MoveButton_C"));
	if (MoveButtonWidgetRef.Class)
	{
		MoveButtonClass = MoveButtonWidgetRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTSelectCharacter> CharacterSelectorWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_SelectCharacter.WBP_SelectCharacter_C"));
	if (CharacterSelectorWidgetClassRef.Class)
	{
		WTSelectCharacterWidgetClass = CharacterSelectorWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTLoadingBeforeIngame> LoadingWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_LoadingBeforeIngame.WBP_LoadingBeforeIngame_C"));
	if (LoadingWidgetClassRef.Class)
	{
		WTLoadingWidgetClass = LoadingWidgetClassRef.Class;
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

	static ConstructorHelpers::FClassFinder<UUserWidget> MatchWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_Loading.WBP_Loading_C"));
	if (MatchWidgetClassRef.Class)
	{
		WTMatchLoadingWidgetClass = MatchWidgetClassRef.Class;
	}

	static ConstructorHelpers::FClassFinder<UWTReadyTimerWidget> ReadyTimerWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_ReadyTimer.WBP_ReadyTimer_C"));
	if (ReadyTimerWidgetClassRef.Class)
	{
		WTReadyTimerWidgetClass = ReadyTimerWidgetClassRef.Class;
	}

	WTKillLogWidgetArray.Init(nullptr, 3);	// 최대 슬롯 개수만큼 초기화
}

void AWTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		FInputModeGameOnly GameOnlyInputMode;
		SetInputMode(GameOnlyInputMode);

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
		
		AttackButtonWidget = CreateWidget<UWTAttackButton>(this, AttackButtonClass);
	
		SkillButtonWidget = CreateWidget<UWTSkillButtonWidget>(this, SkillButtonClass);

		MoveButtonWidget = CreateWidget<UWTMoveButtonWidget>(this, MoveButtonClass);

		WTLoadingWidget = CreateWidget<UWTLoadingBeforeIngame>(this, WTLoadingWidgetClass);
		if (WTLoadingWidget)
		{
			WTLoadingWidget->AddToViewport();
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

		// 공격 버튼 바인딩
		AttackButtonWidget->OnAttackTouchStarted.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnAttackButtonPressed(InGeometry, InGestureEvent);
				}
			});


		AttackButtonWidget->OnAttackTouchMoved.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnAttackButtonDragged(InGeometry, InGestureEvent);
				}
			});


		AttackButtonWidget->OnAttackTouchEnded.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnAttackButtonReleased(InGeometry, InGestureEvent);
				}
			});

		// 스킬 버튼 바인딩
		SkillButtonWidget->OnSkillTouchStarted.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnSkillButtonPressed(InGeometry, InGestureEvent);
				}
			});

		SkillButtonWidget->OnSkillTouchMoved.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnSkillButtonDragged(InGeometry, InGestureEvent);
				}
			});

		SkillButtonWidget->OnSkillTouchEnded.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnSkillButtonReleased(InGeometry, InGestureEvent);
				}
			});

		// 움직임 버튼 바인딩
		MoveButtonWidget->OnMoveTouchStarted.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnMoveButtonPressed(InGeometry, InGestureEvent);
				}
			});

		MoveButtonWidget->OnMoveTouchMoved.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnMoveButtonDragged(InGeometry, InGestureEvent);
				}
			});

		MoveButtonWidget->OnMoveTouchEnded.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnMoveButtonReleased(InGeometry, InGestureEvent);
				}
			});

		UWTGameInstance* WTGI = Cast<UWTGameInstance>(GetGameInstance());
		if (WTGI)
		{
			WTGI->SendQuitGame();
		}
	}

	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTPlayerController::RefreshTimer, 1.0f, true);

	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);

	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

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

void AWTPlayerController::SetAttackWidgetInput(bool NewState)
{
	if (!AttackButtonWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("SetAttackWidgetInput: AttackButtonWidget is nullptr"));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("SetAttackWidgetInput: %s"), NewState ? TEXT("Enable") : TEXT("Disable"));

	// 버튼 활성화/비활성화
	AttackButtonWidget->SetIsEnabled(NewState);

	// 히트테스트만 끄고 시각은 유지하도록
	ESlateVisibility NewVis = NewState
		? ESlateVisibility::Visible
		: ESlateVisibility::HitTestInvisible;  // 화면엔 보이지만 클릭은 무시하도록
	AttackButtonWidget->SetVisibility(NewVis);

	UE_LOG(LogTemp, Log, TEXT("  -> Visibility is now %s"), *UEnum::GetValueAsString(AttackButtonWidget->GetVisibility()));
}


void AWTPlayerController::SetSkillWidgetInput(bool NewState)
{
	if (!SkillButtonWidget) return;
	SkillButtonWidget->SetIsEnabled(NewState);
}

void AWTPlayerController::SetMoveWidgetInput(bool NewState)
{
	if (!MoveButtonWidget) return;
	MoveButtonWidget->SetIsEnabled(NewState);
}

void AWTPlayerController::ShowResultWidget(bool InResult)
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
	if (AttackButtonWidget)
	{
		AttackButtonWidget->RemoveFromParent();
		AttackButtonWidget = nullptr;
	}

	if (SkillButtonWidget)
	{
		SkillButtonWidget->RemoveFromParent();
		SkillButtonWidget = nullptr;
	}

	if (MoveButtonWidget)
	{
		MoveButtonWidget->RemoveFromParent();
		MoveButtonWidget = nullptr;
	}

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

	WTBattleResultWidget = CreateWidget<UWTBattleResult>(this, WTBattleResultWidgetClass);
	if (WTBattleResultWidget)
	{
		AWTPlayerState* WTPS = GetPlayerState<AWTPlayerState>();
		WTBattleResultWidget->AddToViewport();

		WTBattleResultWidget->SetCharacterArray(WTPS->GetTeamCharPairMap());
		WTBattleResultWidget->SetBattleResult(InResult);

		WTBattleResultWidget->OnNextButtonClickDelegate.BindUObject(this, &AWTPlayerController::BattleResultOnClickNextButton);
		WTBattleResultWidget->OnReplayButtonClickDelegate.BindUObject(this, &AWTPlayerController::BattleResultOnClickReplayButton);
	}
}

void AWTPlayerController::BattleResultOnClickNextButton()
{
	WTLoadingWidget = CreateWidget<UWTLoadingBeforeIngame>(this, WTLoadingWidgetClass);
	if (WTLoadingWidget)
	{
		WTLoadingWidget->AddToViewport(2);
		WTLoadingWidget->PlayAnimation(WTLoadingWidget->FadeOut);
	}
}

void AWTPlayerController::BattleResultOnClickReplayButton()
{
	//GetWorld()->GetNetDriver()->Shutdown();

	UWTGameInstance* WTGI = Cast<UWTGameInstance>(GetGameInstance());
	if (WTGI)
	{
		WTGI->SendLogin();
		WTGI->SendMatchingPacket();

		// 매칭 위젯
		WTMatchLoadingWidget = CreateWidget<UUserWidget>(this, WTMatchLoadingWidgetClass);
		if (WTMatchLoadingWidget)
		{
			WTMatchLoadingWidget->AddToViewport(2);
		}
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
// Attack Button Logic
//========================================================================================================================

void AWTPlayerController::Attack()
{
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn)
	{
		AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
		if (PlayerCharacter)
		{
			PlayerCharacter->Attack();
		}
	}
}

void AWTPlayerController::OnAttackButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	AttackButtonInitialPosition = InMouseEvent.GetScreenSpacePosition();
	bIsAttackButtonPressed = true;

	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn)
	{
		AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);

		if (PlayerCharacter && PlayerCharacter->UseTargetIndicator())
		{
			// 플레이어의 캡슐 컴포넌트를 사용하여 발 위치(캡슐 바닥)를 계산
			UCapsuleComponent* CapsuleComp = PlayerCharacter->GetCapsuleComponent();
			if (CapsuleComp)
			{
				FVector CapsuleLocation = CapsuleComp->GetComponentLocation();
				float HalfHeight = CapsuleComp->GetScaledCapsuleHalfHeight();
				// 캡슐의 바닥 위치: CapsuleLocation에서 Z 방향으로 HalfHeight 만큼 내림
				FVector IndicatorSpawnLocation = CapsuleLocation - FVector(0.f, 0.f, HalfHeight);
				UE_LOG(LogTemp, Log, TEXT("Spawning Indicator at: %s"), *IndicatorSpawnLocation.ToString());

				FActorSpawnParameters SpawnParams;
				SpawnParams.Owner = ControlledPawn;
				FRotator SpawnRotation = FRotator::ZeroRotator;
				CurrentTargetIndicator = GetWorld()->SpawnActor<AWTTargetIndicator>(
					AWTTargetIndicator::StaticClass(),
					IndicatorSpawnLocation,
					SpawnRotation,
					SpawnParams
				);
			}
		}
		else {
			// 바닥 위치 계산
			FVector Base = PlayerCharacter->GetCapsuleComponent()->GetComponentLocation();
			float HalfH = PlayerCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
			FVector SpawnLoc = Base - FVector(0, 0, HalfH);

			// 스폰
			FActorSpawnParameters P;
			P.Owner = ControlledPawn;
			CurrentAttackIndicator = GetWorld()->SpawnActor<AWTAttackIndicator>(
				AWTAttackIndicator::StaticClass(), SpawnLoc, FRotator::ZeroRotator, P);

			// 캐릭터 설정값 넘기기
			CurrentAttackIndicator->InitIndicator(
				PlayerCharacter->IndicatorShape,
				PlayerCharacter->IndicatorWidth, PlayerCharacter->IndicatorDepth,
				PlayerCharacter->SectorInnerRadius, PlayerCharacter->SectorOuterRadius, 
				PlayerCharacter->SectorAngleDeg, PlayerCharacter
			);
		}
	}
}

void AWTPlayerController::OnAttackButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bIsAttackButtonPressed) return;
	
	FVector2D CurrentScreenPos = InMouseEvent.GetScreenSpacePosition();
	FVector2D DragDelta = CurrentScreenPos - AttackButtonInitialPosition;

	// 입력이 반전된 플레이어 처리
	AWTCharacterPlayer* InputInvertPlayer = Cast<AWTCharacterPlayer>(GetPawn());
	if (InputInvertPlayer && InputInvertPlayer->IsInvertInputEnabled())
	{
		DragDelta *= -1.0f;
	}

	// UI상의 최대 드래그 거리를 결정합니다.
	float MaxScreenRadius = 0.0f;
	if (AttackButtonWidget && AttackButtonWidget->AttackGuideImage)
	{
		if (UCanvasPanelSlot* CanvasSlotCircle = Cast<UCanvasPanelSlot>(AttackButtonWidget->AttackGuideImage->Slot))
		{
			FVector2D CircleSize = CanvasSlotCircle->GetSize();
			MaxScreenRadius = CircleSize.X * 0.25; // 왜 0.25??
		}
	}

	// 마우스 포인터가 위젯 영역을 벗어난 경우, 또는 드래그 거리가 최대 범위를 초과하는 경우 처리
	if (!MyGeometry.IsUnderLocation(CurrentScreenPos))
	{
		// 위젯 영역 밖이면 최대 드래그 값 적용
		DragDelta = DragDelta.GetSafeNormal() * MaxScreenRadius;
	}
	else if (DragDelta.Size() > MaxScreenRadius)
	{
		// 내부에 있지만 최대 범위를 초과하면 클램핑
		DragDelta = DragDelta.GetSafeNormal() * MaxScreenRadius;
	}

	// UI 드래그 비율 (0 ~ 1), 드래그 거리가 최대 범위를 초과하면 Ratio를 1로 설정
	float DragDistance = DragDelta.Size();
	float Ratio = (DragDistance >= MaxScreenRadius) ? 1.0f : (DragDistance / MaxScreenRadius);

	// UI 드래그 방향을 월드 방향으로 변환
	// UI 오른쪽(DragDelta.X) -> 월드 우측 (Y축), UI 위쪽(-DragDelta.Y) -> 월드 전방 (X축)
	FVector WorldDragDir = FVector(-DragDelta.Y, DragDelta.X, 0.f);
	if (!WorldDragDir.IsNearlyZero())
	{
		WorldDragDir.Normalize();
	}

	// 플레이어의 기준 위치 (예: 액터의 중심)
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
		return;

	AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	if (!PlayerCharacter)
		return;

	FVector PlayerBaseLocation = PlayerCharacter->GetActorLocation();

	if (CurrentTargetIndicator)
	{
		// AttackRange 보다 살짝 작은 값 적용 (예: 95%)
		float MaxWorldOffset = PlayerCharacter->GetTargetIndicatorRange();
		float AdjustedMaxWorldOffset = MaxWorldOffset * 0.95f;
		FVector WorldOffset = WorldDragDir * (Ratio * AdjustedMaxWorldOffset);

		FVector NewIndicatorLocation = PlayerBaseLocation + WorldOffset;
		CurrentTargetIndicator->UpdateLocation(NewIndicatorLocation);
	}

	if (CurrentAttackIndicator)
	{
		float Yaw = FMath::RadiansToDegrees(FMath::Atan2(DragDelta.Y, DragDelta.X));

		auto* Char = Cast<AWTCharacterBase>(GetPawn());
		FVector Base = Char->GetCapsuleComponent()->GetComponentLocation() - 
			FVector(0, 0, Char->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());

		CurrentAttackIndicator->UpdateIndicator(Base, Yaw);
	}

}

void AWTPlayerController::OnAttackButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	bIsAttackButtonPressed = false;

	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn)
	{
		AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);

		// 인디케이터 기능 사용 시
		if (ControlledPawn->IsValidLowLevel() && CurrentTargetIndicator)
		{
			// 어택 인디케이터의 최종 위치를 저장
			FinalTargetIndicatorLocation = CurrentTargetIndicator->GetActorLocation();

			UE_LOG(LogTemp, Warning, TEXT("FinalAttackIndicatorLocation saved: %s"), *FinalTargetIndicatorLocation.ToString());

			// 인디케이터 액터 파괴
			CurrentTargetIndicator->Destroy();
			CurrentTargetIndicator = nullptr;
			  
			// ControlledPawn과 어택 인디케이터 간의 벡터 차 계산
			FVector DeltaVector = FinalTargetIndicatorLocation - ControlledPawn->GetActorLocation();
			if (DeltaVector.Size() > 5.0f)
			{
				// 기존 방식대로 각도를 계산하여 공격 실행
				float AttackAngleRadians = FMath::Atan2(DeltaVector.Y, DeltaVector.X);
				float AttackAngleDegrees = FMath::RadiansToDegrees(AttackAngleRadians);
				PlayerCharacter->AttackWithDirection(AttackAngleDegrees);
			}
			else
			{
				Attack();
			}
		}
		else
		{
			// 인디케이터 기능이 없으면 기존 공격 처리
			FVector2D ReleasePosition = InMouseEvent.GetScreenSpacePosition();
			FVector2D Delta = ReleasePosition - AttackButtonInitialPosition;

			// 현재 컨트롤되는 캐릭터가 bInvertInput 상태이면 Delta 반전
			AWTCharacterPlayer* InputInvertPlayer = Cast<AWTCharacterPlayer>(GetPawn());
			if (InputInvertPlayer && InputInvertPlayer->IsInvertInputEnabled())
			{
				Delta *= -1.0f;
			}
			
			if (CurrentAttackIndicator)
			{
				CurrentAttackIndicator->Destroy();
				CurrentAttackIndicator = nullptr;
			}

			if (Delta.SizeSquared() > 5.f) // 임계값 조정
			{
				float AngleRadians = FMath::Atan2(Delta.Y, Delta.X);
				float AttackAngleDegrees = FMath::RadiansToDegrees(AngleRadians);

				APawn* ExistPawn = GetPawn();
				if (ExistPawn)
				{
					AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(ExistPawn);
					if (WTCharacter)
					{
						WTCharacter->AttackWithDirection(AttackAngleDegrees + 90); // 90도 각도 보정 (90도 돌아간 원인을 모르겠음)
					}
				}
			}
			else
			{
				// 클릭만 했을 때 처리
				Attack();
			}
		}
	}

	// 입력 모드 복구
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
}

//========================================================================================================================
// Skill Button Logic
//========================================================================================================================

void AWTPlayerController::Skill()
{
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn)
	{
		AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
		if (WTCharacter)
		{
			WTCharacter->Skill();
		}
	}
}

void AWTPlayerController::OnSkillButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	SkillButtonInitialPosition = InMouseEvent.GetScreenSpacePosition();
	bIsSkillButtonPressed = true;

	APawn* ControlledPawn = GetPawn();
	AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	if (!WTCharacter) return;

	UE_LOG(LogTemp, Warning, TEXT("OnSkillButtonPressed (Client)- Controller CachedSkillRemote set to: %s"), *CachedSkillRemote.ToString());

	// 1. 드래그 방식이 아닐 때: 즉시 스킬 실행
	if (!WTCharacter->IsUsingSkillJoystick())
	{
		WTCharacter->Skill();
		return;
	}

	// 2. 인디케이터 사용하면서 드래그 방식을 사용할 때
	if (WTCharacter->IsUsingSkillJoystick() && WTCharacter->IsUsingSkillIndicator())
	{
		FActorSpawnParameters SpawnParams;
		FVector SpawnLoc = WTCharacter->GetActorLocation();
		CurrentSkillIndicator = GetWorld()->SpawnActor<AWTSkillRangeIndicator>(
			AWTSkillRangeIndicator::StaticClass(),
			SpawnLoc, FRotator::ZeroRotator, SpawnParams);

		if (CurrentSkillIndicator)
		{
			CurrentSkillIndicator->InitSkillRange(WTCharacter->GetSkillRange(), WTCharacter->GetSkillRadius());
			CurrentSkillIndicator->SetOwner(this);
			CurrentSkillIndicator->ShowSkillRange();
		}
	}

	if (WTCharacter->IsUsingSkillJoystick() && WTCharacter->IsUsingPortalIndicator())
	{
		FVector SpawnLoc = WTCharacter->GetActorLocation();
		SpawnLoc.Z = 1.f;   // Z 고정

		FActorSpawnParameters Params;
		Params.Owner = GetPawn();
		CurrentPortalIndicator = GetWorld()->SpawnActor<AWTPortalIndicator>(
			AWTPortalIndicator::StaticClass(),
			SpawnLoc, FRotator::ZeroRotator,
			Params
		);
		return;
	}

	// 3. 드래그 방식만 사용할 때
	if (WTCharacter->IsUsingSkillJoystick() && !WTCharacter->IsUsingSkillIndicator())
	{
		// 처리 안함
	}
	
	bIsSkillButtonPressed = true;
}

void AWTPlayerController::OnSkillButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bIsSkillButtonPressed)
		return;

	// 1) 화면상의 Δ 계산
	FVector2D CurrentScreenPos = InMouseEvent.GetScreenSpacePosition();
	FVector2D DragDelta = CurrentScreenPos - SkillButtonInitialPosition;

	// 2) 입력 반전 처리 (필요 시)
	if (auto* P = Cast<AWTCharacterPlayer>(GetPawn()))
		if (P->IsInvertInputEnabled())
			DragDelta *= -1.0f;

	// 3) UI상의 최대 반경 구하기 (가이드 이미지의 반)
	float MaxScreenRadius = 0.f;
	if (SkillButtonWidget && SkillButtonWidget->SkillGuideImage)
	{
		if (auto* CanvasSlot = Cast<UCanvasPanelSlot>(
			SkillButtonWidget->SkillGuideImage->Slot))
		{
			FVector2D Size = CanvasSlot->GetSize();
			MaxScreenRadius = Size.X * 0.25f;
		}
	}

	// 4) 영역 밖→클램핑
	if (!MyGeometry.IsUnderLocation(CurrentScreenPos))
	{
		// 위젯 영역 밖이면 최대 드래그 값 적용
		DragDelta = DragDelta.GetSafeNormal() * MaxScreenRadius;
	}
	else if (DragDelta.Size() > MaxScreenRadius)
	{
		// 내부에 있지만 최대 범위를 초과하면 클램핑
		DragDelta = DragDelta.GetSafeNormal() * MaxScreenRadius;
	}

	// 5) 0~1 비율
	float DragDistance = DragDelta.Size();
	float Ratio = (DragDistance >= MaxScreenRadius) ? 1.0f : (DragDistance / MaxScreenRadius);

	// 6) UI → 월드 방향 매핑
	//    UI 우(+) → 월드 +Y, UI 상(–Y) → 월드 +X
	FVector WorldDir = FVector(-DragDelta.Y, DragDelta.X, 0.f);
	if (!WorldDir.IsNearlyZero())
	{
		WorldDir.Normalize();
	}

	if (CurrentSkillIndicator)
	{
		// 7) 스킬 사거리 만큼 스케일
		float SkillRange = CurrentSkillIndicator->GetSkillRange();
		float AdjustSkillRangeOffset = SkillRange * 0.95f;
		FVector WorldOffset = WorldDir * (Ratio * AdjustSkillRangeOffset);

		// 8) 캐릭터 중심 기준 위치 결정
		FVector PawnLoc = GetPawn()->GetActorLocation();
		PawnLoc.Z = 0.f;
		FVector NewWorldLoc = PawnLoc + WorldOffset;

		// 9) 인디케이터 이동
		CurrentSkillIndicator->SetIndicatorLocation(NewWorldLoc);
	}

	if (CurrentPortalIndicator)
	{
		FVector WorldDirection = FVector(-DragDelta.Y, DragDelta.X, 0.f);
		WorldDirection.Normalize();

		constexpr float MaxPortalDist = 100.f;  // 1m = 100cm
		FVector PawnLoc = GetPawn()->GetActorLocation();
		PawnLoc.Z = 1.f;

		float RatioPortal = FMath::Min(1.f, DragDelta.Size() / MaxScreenRadius);
		FVector NewLoc = PawnLoc + WorldDirection * (RatioPortal * MaxPortalDist);

		CurrentPortalIndicator->UpdateLocation(NewLoc);
	}
}

void AWTPlayerController::OnSkillButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	UE_LOG(LogTemp, Warning, TEXT("OnSkillButtonReleased"));

	// Dragging을 거치지않은 경우 예외 처리
	if (!bIsSkillButtonPressed) return;
	bIsSkillButtonPressed = false;

	// 컨트롤 중인 캐릭터 가져오기
	APawn* ControlledPawn = GetPawn();
	auto* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	if (!PlayerCharacter) return;

	// 2. 스킬 인디케이터 + 드래그 방식 처리	(디센트, 매드)
	if (PlayerCharacter->IsUsingSkillIndicator())	
	{
		// 드래그로 결정된 위치 가져오기
		FVector FinalSkillIndicatorLocation = CurrentSkillIndicator->GetActorLocation();

		// 스킬 생성 위치를 바라보도록 회전 
		FVector StartLoc = PlayerCharacter->GetActorLocation();
		FVector TargetLoc = FinalSkillIndicatorLocation;
		TargetLoc.Z = StartLoc.Z;
		FRotator R = UKismetMathLibrary::FindLookAtRotation(StartLoc, TargetLoc);
		PlayerCharacter->SetActorRotation(R);

		UE_LOG(LogTemp, Warning, TEXT("R : %s"), *R.ToString());

		CachedSkillRemote = FinalSkillIndicatorLocation;
		ServerRPCSetCachedSkillRemote(FinalSkillIndicatorLocation);

		// 인디케이터 제거
		CurrentSkillIndicator->Destroy();
		CurrentSkillIndicator = nullptr;
	}
	else if (PlayerCharacter->IsUsingPortalIndicator())
	{
		bool bOk = CurrentPortalIndicator->IsPlacementValid();

		FVector FinalLoc = CurrentPortalIndicator->GetActorLocation();

		// 인디케이터 삭제
		CurrentPortalIndicator->Destroy();
		CurrentPortalIndicator = nullptr;

		if (bOk)
		{
			// 설치된 위치를 바라보도록 회전
			FVector StartLoc = PlayerCharacter->GetActorLocation();
			FVector TargetLoc = FinalLoc;
			TargetLoc.Z = StartLoc.Z;  
			FRotator R = UKismetMathLibrary::FindLookAtRotation(StartLoc, TargetLoc);
			PlayerCharacter->SetActorRotation(R);

			// 서버에 위치 동기화 후 스킬 실행
			CachedSkillRemote = FinalLoc;
			ServerRPCSetCachedSkillRemote(FinalLoc);

			PlayerCharacter->Skill();
		}

		// 실패 시 그냥 취소
		return;
	}
	else if (PlayerCharacter->IsUsingSkillJoystick() && !PlayerCharacter->IsUsingSkillIndicator()) // 드래그 방식만 처리 (Rico, Sley)
	{
		// 1) 화면 Δ 계산
		FVector2D ReleasePos = InMouseEvent.GetScreenSpacePosition();
		FVector2D Delta = ReleasePos - SkillButtonInitialPosition;
		if (PlayerCharacter->IsInvertInputEnabled())
			Delta *= -1.0f;

		// 2) 월드 벡터 매핑
		FVector WorldDir(-Delta.Y, Delta.X, 0.0f);
		if (WorldDir.SizeSquared() > FMath::Square(5.0f))
		{
			WorldDir.Normalize();
			float Deg = FMath::RadiansToDegrees(FMath::Atan2(WorldDir.Y, WorldDir.X));;

			// 로컬 회전 
			FRotator LocalRot(0.0f, Deg, 0.0f);
			PlayerCharacter->SetActorRotation(LocalRot);
			PlayerCharacter->GetController()->SetControlRotation(LocalRot);

			// cache 갱신 & RPC 호출
			FVector ToCache(0.0f, 0.0f, Deg);
			CachedSkillRemote = ToCache;
			ServerRPCSetCachedSkillRemote(ToCache);

			UE_LOG(LogTemp, Warning, TEXT("Deg : %s"), *PlayerCharacter->GetActorRotation().ToString());
		}
		else  // 순수 탭(드래그 없음): 캐릭터가 현재 바라보는 방향을 서버에 동기화
		{
			// 액터의 회전 방향을 꺼냄		
			FRotator CurRot = PlayerCharacter->GetActorRotation();

			// 로컬 캐릭터와 컨트롤러에 회전 동기화
			PlayerCharacter->SetActorRotation(CurRot);
			PlayerCharacter->GetController()->SetControlRotation(CurRot);

			// 서버에 방향값 전송
			FVector ToCache(CurRot.Pitch, CurRot.Roll, CurRot.Yaw);
			CachedSkillRemote = ToCache;
			ServerRPCSetCachedSkillRemote(ToCache);

			// 즉시 스킬 실행
			PlayerCharacter->Skill();
			return;
		}
	}
		// 공통 로직
		PlayerCharacter->Skill();
}

void AWTPlayerController::ServerRPCSetCachedSkillRemote_Implementation(FVector_NetQuantize NewRotation)
{
	CachedSkillRemote = NewRotation;
	UE_LOG(LogTemp, Warning, TEXT("ServerRPCSetCachedSkillRotation_Implementation (Server)- Controller CachedSkillRotation set to: %s"), *CachedSkillRemote.ToString());
}

//========================================================================================================================
// Move Button Logic
//========================================================================================================================

void AWTPlayerController::OnMoveButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	// 터치 시작 시 이동 입력 활성화 플래그
	bIsMoveButtonPressed = true;
}

void AWTPlayerController::OnMoveButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bIsMoveButtonPressed || !MoveButtonWidget)
		return;

	// 1) 위젯으로부터 현재 노브 오프셋 가져오기
	FVector2D Offset = MoveButtonWidget->GetCurrentKnobOffset();

	// 2) 캐시에 저장 (틱에서 재생)
	CachedMoveOffset = Offset;
	
	// 3) 즉시 반응도 원하면 한 번만 호출
	ProcessMoveInput(Offset);
}

void AWTPlayerController::OnMoveButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	bIsMoveButtonPressed = false;
	CachedMoveOffset = FVector2D::ZeroVector;  // 캐시 초기화

	if (APawn* MovePawn = GetPawn())
	{
		if (UCharacterMovementComponent* MoveComp = MovePawn->FindComponentByClass<UCharacterMovementComponent>())
		{
			MoveComp->StopMovementImmediately();
		}
	}
}

// 매 프레임마다 입력 재생
void AWTPlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
	
	if (bIsMoveButtonPressed && !CachedMoveOffset.IsNearlyZero())
	{
		ProcessMoveInput(CachedMoveOffset);
	}
}

// 실제 월드 방향 계산 & AddMovementInput
void AWTPlayerController::ProcessMoveInput(const FVector2D & Offset)
{
	// UI→월드 변환
	FVector WorldDir(-Offset.Y, Offset.X, 0.f);
	if (auto* P = Cast<AWTCharacterPlayer>(GetPawn()))
	{
		if (P->IsInvertInputEnabled())
			WorldDir *= -1.f;
		}

		// 최대 반경
		float MaxRadius = 0.f;
	if (MoveButtonWidget->MoveGuideImage)
	{
		if (UCanvasPanelSlot* PanSlot = Cast<UCanvasPanelSlot>(MoveButtonWidget->MoveGuideImage->Slot))
		{
			MaxRadius = PanSlot->GetSize().X * 0.5f;
		}
	}
	
	// 세기
	float Strength = (MaxRadius > 0.f)
		? FMath::Clamp(Offset.Size() / MaxRadius, 0.f, 1.f)
		: 0.f;
	
	if (!WorldDir.IsNearlyZero() && Strength > 0.f)
	{
		WorldDir.Normalize();

		// 컨트롤러 회전 갱신
		FRotator DesiredRot = FRotationMatrix::MakeFromX(WorldDir).Rotator();
		SetControlRotation(DesiredRot);

		// 이동 입력
		if (APawn* MovePawn = GetPawn())
		{
			MovePawn->AddMovementInput(WorldDir, Strength);
		}
	}
}

//========================================================================================================================
// Timer Button Logic
//========================================================================================================================

void AWTPlayerController::RefreshTimer()
{
	AWTGameState* GameState = Cast<AWTGameState>(GetWorld()->GetGameState());
	
	float NewTime = GameState->RemainingTime;

	ChangeTimerText(NewTime);
}

void AWTPlayerController::ChangeTimerText(float RemainingTime)
{
	float NewTime = RemainingTime;

	//UE_LOG(LogTemp, Log, TEXT("%s - %f"), TEXT("ChangeTimerText"), NewTime);

	if (WTTopBarWidget)
	{
		WTTopBarWidget->SetTimerText(WTTopBarWidget->CreateTimerText(NewTime));

		if (NewTime > 30.0f && NewTime <= 90.0f)
		{
			WTTopBarWidget->SetTimerTextColor(FLinearColor::Yellow);
		}
		else if (NewTime <= 30.0f)
		{
			WTTopBarWidget->SetTimerTextColor(FLinearColor::Red);
		}
	}
	else
	{
		//UE_LOG(LogTemp, Log, TEXT("%s - %s"), TEXT("WTTopBarWidget is Null"), Log_GetLocalRole );
	}
}

void AWTPlayerController::UpdateTeamScore(uint8 RedTeamScore, uint8 BlueTeamScore)
{
	if (WTTopBarWidget)
	{
		WTTopBarWidget->SetTeamScore(RedTeamScore, BlueTeamScore);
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
		WTTopBarWidget->SetCharacterImage(WTPS->GetTeamCharPairMap());
		UE_LOG(LogTemp, Log, TEXT("SetTopBarImage()"));
	}

	FTimerHandle LoadingHandle;
	GetWorldTimerManager().SetTimer(LoadingHandle, FTimerDelegate::CreateLambda([this] {
		if (WTLoadingWidget)
		{
			WTLoadingWidget->WidgetEnd();
		}
		}), 3.0f, false);
	
}

void AWTPlayerController::OnSelectorRemoved()
{
	if (!IsLocalController())
	{
		return;
	}

	if (WTSelectCharacterWidget)
	{
		WTSelectCharacterWidget = nullptr;
	}
	// topbar 는 selector 지워진 후에 바인딩하도록 변경.
	if (WTTopBarWidget)
	{
		WTTopBarWidget->AddToViewport(1);
	}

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
		}), 3.0f, false);
}

void AWTPlayerController::OnSelectedCharacterChanged(const ECharacterType& InCharacterType)
{	// 로컬에서 캐릭터 선택 위젯에서 캐릭터 버튼 클릭시에 호출되는 델리게이트 함수.
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	
	ServerRPCCharacterChangeRequest(InCharacterType);
}

void AWTPlayerController::OnCharacterConfirmed()
{	// 캐릭터 선택 후, 완료버튼 눌러서 캐릭터 확정하기.
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	ServerRPCCharacterConfirmed();
	if (WTLoadingWidget)
	{
		WTLoadingWidget = nullptr;
	}
}

void AWTPlayerController::SetCharacterSelectButton(uint8 InButtonState)
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	// 다른 캐릭터가 위젯에서 캐릭터 변경시에
	WTSelectCharacterWidget->SetButtonState(InButtonState);
}

void AWTPlayerController::UpdateSelectCharacterRemainingTime(float InNewTime)
{
	if (WTSelectCharacterWidget)
	{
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
		WTPS->SetCharacterConfirmedFlag();
	}
}

void AWTPlayerController::ClientRPCButtonState_Implementation(uint8 InNewState)
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);

	SetCharacterSelectButton(InNewState);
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
