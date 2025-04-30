// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"
#include "Character/WTCharacterPlayer.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "UI/WTHUDWidget.h"
#include "ActorIndicator/WTShowSkillRangeActor.h"
#include "Components/InputComponent.h"
#include "UI/WTAttackButton.h"
#include "UI/WTSkillButtonWidget.h"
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

AWTPlayerController::AWTPlayerController()
{

	static ConstructorHelpers::FClassFinder<UWTHUDWidget> WTHUDWidgetRef(TEXT("/Game/WTIIN/UI/WBP_WTHUD.WBP_WTHUD_C"));
	if (WTHUDWidgetRef.Class)
	{
		WTHUDWidgetClass = WTHUDWidgetRef.Class;
	}

	// Timer section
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
}

void AWTPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		FInputModeGameOnly GameOnlyInputMode;
		SetInputMode(GameOnlyInputMode);

		// Widget Binding
		WTHUDWidget = CreateWidget<UWTHUDWidget>(this, WTHUDWidgetClass);
		if (WTHUDWidget)
		{
			WTHUDWidget->AddToViewport();
		}

		WTTopBarWidget = CreateWidget<UWTTopBar>(this, WTTopBarWidgetClass);
		if (WTTopBarWidget)
		{
			WTTopBarWidget->AddToViewport();
		}
		

		AttackButtonWidget = CreateWidget<UWTAttackButton>(this, AttackButtonClass);
		if (AttackButtonWidget)
		{
			AttackButtonWidget->AddToViewport();
		}

		SkillButtonWidget = CreateWidget<UWTSkillButtonWidget>(this, SkillButtonClass);
		if (SkillButtonWidget)
		{
			SkillButtonWidget->AddToViewport();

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

		// 터치 시작 이벤트 바인딩
		AttackButtonWidget->OnAttackTouchStarted.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnAttackButtonPressed(InGeometry, InGestureEvent);
				}
			});

		// 터치 이동 이벤트 바인딩
		AttackButtonWidget->OnAttackTouchMoved.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerController>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnAttackButtonDragged(InGeometry, InGestureEvent);
				}
			});

		// 터치 종료 이벤트 바인딩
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

	DesiredCharacterIndex = 1;  // 기본값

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
}

void AWTPlayerController::OnPossess(APawn* aPawn) 
{
	Super::OnPossess(aPawn);

	// 기존 HUD 위젯이 존재하는 경우
	if (UWTHUDWidget* HUDWidget = Cast<UWTHUDWidget>(WTHUDWidget))
	{
		// 새 Pawn이 IWTCharacterHUDInterface를 구현하고 있다면, HUD 위젯의 재설정을 요청합니다.
		IWTCharacterHUDInterface* CharacterHUD = Cast<IWTCharacterHUDInterface>(aPawn);
		if (CharacterHUD)
		{
			CharacterHUD->SetupHUDWidget(HUDWidget);
		}
	}

	GetPawn()->EnableInput(this);
}

void AWTPlayerController::ServerSetSelectedCharacter_Implementation(TSubclassOf<AActor> NewCharacterClass)
{
	if (UWTGameInstance* GI = Cast<UWTGameInstance>(GetGameInstance()))
	{
		GI->SelectedCharacter = NewCharacterClass;
		UE_LOG(LogTemp, Log, TEXT("Server: SelectedCharacter set to %s"), *GetNameSafe(NewCharacterClass));
	}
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
	bool NewTeam = !(WTPlayerState->GetTeam());
//	GetPawn()->DisableInput(this);
	UE_LOG(LogTemp, Log, TEXT("DesiredCharacterIndex = %d"), DesiredCharacterIndex);
	ServerRPCChangeSelection(DesiredCharacterIndex, NewTeam);
}

void AWTPlayerController::SetAttackWidgetInput(bool NewState)
{
	AttackButtonWidget->SetIsEnabled(NewState);
}

void AWTPlayerController::SetSkillWidgetInput(bool NewState)
{
	SkillButtonWidget->SetIsEnabled(NewState);
}

void AWTPlayerController::ServerRPCChangeSelection_Implementation(int32 NewCharacterIndex, bool NewTeam)
{// RPC
	UE_LOG(LogTemp, Warning, TEXT("ServerChangeSelection called with NewCharacterIndex: %d, NewTeam: %d"), NewCharacterIndex, NewTeam);

	// 업데이트된 값 저장 (검증 가능)
	DesiredCharacterIndex = FMath::Clamp(NewCharacterIndex, 1, 7);

	// 디버깅용이기 때문에 단순화함.
	if (AGameModeBase* GM = GetWorld()->GetAuthGameMode())
	{
		APlayerState* NewState = GetPawn()->GetPlayerState<APlayerState>();

		IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(NewState);
		WTPlayerState->SetTeam(NewTeam);
		AWTCharacterBase* WTCharacter = Cast<AWTCharacterBase>(GetPawn());
		if (WTCharacter)
		{
			WTCharacter->SetTeamCollisionPreset();
		}

		GM->RestartPlayer(this);
	}
}

void AWTPlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTPlayerController, DesiredCharacterIndex);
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
		if (PlayerCharacter && PlayerCharacter->UseAttackIndicator())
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
				CurrentAttackIndicator = GetWorld()->SpawnActor<AWTTargetIndicator>(
					AWTTargetIndicator::StaticClass(),
					IndicatorSpawnLocation,
					SpawnRotation,
					SpawnParams
				);
			}
		}
	}
}

void AWTPlayerController::OnAttackButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bIsAttackButtonPressed || !CurrentAttackIndicator)
	{
		return;
	}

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


	// 플레이어의 기준 위치 (예: 액터의 중심)
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
		return;

	AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	if (!PlayerCharacter)
		return;

	FVector PlayerBaseLocation = PlayerCharacter->GetActorLocation();

	// UI 드래그 방향을 월드 방향으로 변환
	// UI 오른쪽(DragDelta.X) -> 월드 우측 (Y축), UI 위쪽(-DragDelta.Y) -> 월드 전방 (X축)
	FVector WorldDragDir = FVector(-DragDelta.Y, DragDelta.X, 0.f);
	if (!WorldDragDir.IsNearlyZero())
	{
		WorldDragDir.Normalize();
	}

	// AttackRange 보다 살짝 작은 값 적용 (예: 95%)
	float MaxWorldOffset = PlayerCharacter->GetAttackIndicatorRange();
	float AdjustedMaxWorldOffset = MaxWorldOffset * 0.95f;
	FVector WorldOffset = WorldDragDir * (Ratio * AdjustedMaxWorldOffset);

	FVector NewIndicatorLocation = PlayerBaseLocation + WorldOffset;
	CurrentAttackIndicator->UpdateLocation(NewIndicatorLocation);
}

void AWTPlayerController::OnAttackButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	bIsAttackButtonPressed = false;

	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn)
	{
		AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);

		// 인디케이터 기능 사용 시
		if (ControlledPawn->IsValidLowLevel() && CurrentAttackIndicator)
		{
			// 어택 인디케이터의 최종 위치를 저장
			FinalAttackIndicatorLocation = CurrentAttackIndicator->GetActorLocation();

			UE_LOG(LogTemp, Warning, TEXT("FinalAttackIndicatorLocation saved: %s"), *FinalAttackIndicatorLocation.ToString());

			// 인디케이터 액터 파괴
			CurrentAttackIndicator->Destroy();
			CurrentAttackIndicator = nullptr;

			// ControlledPawn과 어택 인디케이터 간의 벡터 차 계산
			FVector DeltaVector = FinalAttackIndicatorLocation - ControlledPawn->GetActorLocation();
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
				// 클릭만 했을때 처리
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
	APawn* ControlledPawn = GetPawn();
	auto* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	if (!PlayerCharacter) return;

	// 1. 드래그 방식이 아닐 때: 즉시 스킬 실행
	if (!PlayerCharacter->UseSkillJoystick())
	{
		PlayerCharacter->Skill();
		return;
	}

	// 2. 인디케이터 사용하면서 드래그 방식을 사용할 때
	if (PlayerCharacter && PlayerCharacter->UseSkillIndicator())
	{
		FActorSpawnParameters SpawnParams;
		ShowSkillRangeActor = GetWorld()->SpawnActor<AWTShowSkillRangeActor>(AWTShowSkillRangeActor::StaticClass(),
			FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);

		if (ShowSkillRangeActor)
		{
			ShowSkillRangeActor->InitSkillRange(PlayerCharacter->GetSkillRange(), PlayerCharacter->GetSkillRadius());
			ShowSkillRangeActor->SetOwner(this);
			ShowSkillRangeActor->ShowSkillRange();
		}
	}
	bIsSkillButtonPressed = true;
	
	// 3. 드래그 방식만 사용

}

void AWTPlayerController::OnSkillButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
}

void AWTPlayerController::OnSkillButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	UE_LOG(LogTemp, Warning, TEXT("OnSkillButtonReleased"));

	if (!bIsSkillButtonPressed) return;
	bIsSkillButtonPressed = false;

	APawn* ControlledPawn = GetPawn();
	auto* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	if (!PlayerCharacter) return;

	// 1. 드래그 방식이 아닐 때(UseSkillJoystick==false)는 이미 리턴됐으므로 여기선 무조건 드래그 방식

	// 2. 스킬 인디케이터 + 드래그 방식 처리
	// Skill Indicator 사용하는 경우
	if (PlayerCharacter->UseSkillIndicator())
	{
		CachedSkillRemote.X = ControlledPawn->GetActorRotation().Pitch;
		CachedSkillRemote.Y = ControlledPawn->GetActorRotation().Roll;
		CachedSkillRemote.Z = ControlledPawn->GetActorRotation().Yaw;

		UE_LOG(LogTemp, Warning, TEXT("OnSkillButtonPressed (Client)- Controller CachedSkillRemote set to: %s"), *CachedSkillRemote.ToString());

		AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
		if (WTCharacter)
		{
			// 스킬 위치 동기화에 사용할 벡터
			// Skill Indicator 사용하는 경우
			if (WTCharacter->IsUsingSkillIndicator())
			{
				FVector2D MouseLocation = FSlateApplication::Get().GetCursorPos();
				if (!SkillButtonWidget->SkillButtonImage->GetCachedGeometry().IsUnderLocation(MouseLocation))
				{
					FVector TargetLoc = ShowSkillRangeActor->GetMouseLocation();
					
					CachedSkillRemote = TargetLoc;	
					ServerRPCSetCachedSkillRotation(TargetLoc);

					ShowSkillRangeActor->Destroy();

					UE_LOG(LogTemp, Warning, TEXT("Use SkillIndicator Logic"));
				}
			}
			else
			{
				FVector NewRotation = CachedSkillRemote;	// 리코 스킬에서 사용하기 위해서 방향값 전달.
				ServerRPCSetCachedSkillRotation(NewRotation);
				UE_LOG(LogTemp, Warning, TEXT("Default Skill Logic"));
			}

			WTCharacter->Skill();

			if (ShowSkillRangeActor)
			{
				ShowSkillRangeActor->HideSkillRange();
			}
		}
	}
	else
	{
		// 사용하지 않는 경우
		FVector SelfLoc = PlayerCharacter->GetActorLocation();
		PlayerCharacter->SetPendingSkillLocation(SelfLoc);
		PlayerCharacter->ServerSetPendingSkillLocation(SelfLoc);

		UE_LOG(LogTemp, Warning, TEXT("Default Skill Logic"));
			
	}

	// 공통 로직
	PlayerCharacter->Skill();

	if (ShowSkillRangeActor)
	{
		ShowSkillRangeActor->HideSkillRange();
	}
		
	FVector NewRotation;
	NewRotation.X = CachedSkillRotation.Pitch;
	NewRotation.Y = CachedSkillRotation.Yaw;
	NewRotation.Z = CachedSkillRotation.Roll;
	ServerRPCSetCachedSkillRotation(NewRotation);
	
}

void AWTPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindTouch(IE_Released, this, &AWTPlayerController::OnGlobalTouchReleased);
}

void AWTPlayerController::OnGlobalTouchReleased(const ETouchIndex::Type FingerIndex, const FVector Location)
{
	UE_LOG(LogTemp, Warning, TEXT("OnGlobalTouchReleased"));

	if (SkillButtonWidget)
	{
		FPointerEvent PointerEvent;
		SkillButtonWidget->NativeOnTouchEnded(FGeometry(), PointerEvent);
	}
}

FVector AWTPlayerController::GetMouseLocation()
{
	FVector CharacterLocation = GetPawn()->GetActorLocation();
	FVector HitLocation;

	FHitResult HitResult;
	if (GetHitResultUnderCursor(ECC_Visibility, false, HitResult))
	{
		HitLocation = HitResult.ImpactPoint;
	}

	FVector Direction = HitLocation - CharacterLocation;

	if (Direction.Size() > ShowSkillRangeActor->GetSkillRange())
	{
		HitLocation = CharacterLocation + Direction.GetSafeNormal() * ShowSkillRangeActor->GetSkillRange();
	}
	HitLocation.Z = 0.f;

	return HitLocation;
}

void AWTPlayerController::ServerRPCSetCachedSkillRotation_Implementation(FVector_NetQuantize NewRotation)
{
	CachedSkillRemote = NewRotation;
	UE_LOG(LogTemp, Warning, TEXT("ServerRPCSetCachedSkillRotation_Implementation (Server)- Controller CachedSkillRemote set to: %s"), *CachedSkillRemote.ToString());
}

//========================================================================================================================
// Timer Button Logic
//========================================================================================================================

void AWTPlayerController::RefreshTimer()
{
	AWTGameState* GameState = Cast<AWTGameState>(GetWorld()->GetGameState());
	
	float NewTime = GameState->GetRemainingTime();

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

