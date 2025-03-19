// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"
#include "Character/WTCharacterPlayer.h"
#include "UI/WTHUDWidget.h"
#include "Actor/WTShowSkillRangeComponent.h"
#include "UI/WTAttackButton.h"
#include "UI/WTSkillButtonWidget.h"
#include "UI/WTSkillCooldownWidget.h"
#include "UI/WTTopBar.h"
#include "Components/CapsuleComponent.h"
#include "Components/CanvasPanelSlot.h"
#include "Blueprint/UserWidget.h"
#include "Game/WTGameState.h"
#include "WTIIN.h"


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
	ensure(SkillButtonWidgetRef.Class);
	if (SkillButtonWidgetRef.Class)
	{
		SkillButtonClass = SkillButtonWidgetRef.Class;
	}

	ShowSkillRangeComponent = CreateDefaultSubobject<UWTShowSkillRangeComponent>(TEXT("Indicator"));
	ShowSkillRangeComponent->SetupAttachment(RootComponent);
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


		SkillButtonWidget = CreateWidget<UWTSkillButtonWidget>(this, SkillButtonClass);
		if (SkillButtonWidget)
		{
			SkillButtonWidget->AddToViewport();
		}
	}

	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, this, &AWTPlayerController::RefreshTimer, 1.0f, true);

	bShowMouseCursor = true;

	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);

	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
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

	// 현재 마우스 위치와 드래그 시작 위치의 차이 (UI상)
	FVector2D CurrentScreenPos = InMouseEvent.GetScreenSpacePosition();
	FVector2D DragDelta = CurrentScreenPos - AttackButtonInitialPosition;

	// 플레이어(액터) 가져오기
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
		return;

	AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	if (!PlayerCharacter)
		return;

	// 플레이어의 월드 기준 위치 및 공격 범위
	FVector PlayerBaseLocation = PlayerCharacter->GetActorLocation();
	float AttackIndicatorRange = PlayerCharacter->GetAttackIndicatorRange();

	// 플레이어 기준 위치를 화면 좌표로 변환
	FVector2D PlayerScreenPos;
	GetOwningPlayer()->ProjectWorldLocationToScreen(PlayerBaseLocation, PlayerScreenPos);

	// 예시: 플레이어의 전방으로 AttackIndicatorRange만큼 떨어진 지점을 월드 좌표에서 구함.
	// (만약 다른 방향을 기준으로 하고 싶다면 해당 벡터로 변경)
	FVector WorldTarget = PlayerBaseLocation + PlayerCharacter->GetActorForwardVector() * AttackIndicatorRange;
	FVector2D TargetScreenPos;
	GetOwningPlayer()->ProjectWorldLocationToScreen(WorldTarget, TargetScreenPos);

	// 화면 상에서 AttackIndicatorRange에 해당하는 최대 드래그 거리 계산
	float ComputedMaxScreenRadius = (TargetScreenPos - PlayerScreenPos).Size();

	// UI 드래그 거리를 클램핑
	if (DragDelta.Size() > ComputedMaxScreenRadius)
	{
		DragDelta = DragDelta.GetSafeNormal() * ComputedMaxScreenRadius;
	}

	// UI 드래그 비율 (0 ~ 1)
	float Ratio = DragDelta.Size() / ComputedMaxScreenRadius;

	// UI 드래그 방향을 월드 좌표계의 방향으로 변환 (예: UI 오른쪽->월드 Y축, 위쪽->월드 X축)
	FVector WorldDragDir = FVector(-DragDelta.Y, DragDelta.X, 0.f);
	if (!WorldDragDir.IsNearlyZero())
	{
		WorldDragDir.Normalize();
	}

	// 월드 오프셋: 최대 공격 범위에 UI 비율을 곱함
	FVector WorldOffset = WorldDragDir * (Ratio * AttackIndicatorRange);

	// 최종 인디케이터 위치 계산
	FVector NewIndicatorLocation = PlayerBaseLocation + WorldOffset;

	// 인디케이터 위치 업데이트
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
			// 인디케이터 기능이 없으면 기본 공격 처리
			Attack();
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
			ShowSkillRangeComponent->ShowSkillRange(50.f, 50.f);
		}
	}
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

