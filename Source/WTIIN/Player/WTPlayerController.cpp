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

	// 플레이어 기준 위치(예: 캡슐의 바닥)를 구합니다.
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
		return;

	AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	FVector PlayerReference;
	if (PlayerCharacter)
	{
		if (UCapsuleComponent* CapsuleComp = PlayerCharacter->GetCapsuleComponent())
		{
			FVector CapsuleLocation = CapsuleComp->GetComponentLocation();
			float HalfHeight = CapsuleComp->GetScaledCapsuleHalfHeight();
			PlayerReference = CapsuleLocation - FVector(0.f, 0.f, HalfHeight);
		}
		else
		{
			PlayerReference = ControlledPawn->GetActorLocation();
		}
	}
	else
	{
		PlayerReference = ControlledPawn->GetActorLocation();
	}

	// deproject 터치 시작 시 스크린 좌표(AttackButtonInitialPosition)와 현재 터치 좌표를, 
	// 플레이어 기준 평면(수평 평면, normal = (0,0,1), 점 = PlayerReference)을 기준으로 월드 좌표로 변환합니다.
	FVector WorldOriginInitial, WorldDirInitial;
	if (!DeprojectScreenPositionToWorld(AttackButtonInitialPosition.X, AttackButtonInitialPosition.Y, WorldOriginInitial, WorldDirInitial))
		return;

	FVector WorldOriginCurrent, WorldDirCurrent;
	FVector2D CurrentScreenPos = InMouseEvent.GetScreenSpacePosition();
	if (!DeprojectScreenPositionToWorld(CurrentScreenPos.X, CurrentScreenPos.Y, WorldOriginCurrent, WorldDirCurrent))
		return;

	// 플레이어 기준 평면과의 교차점을 구합니다.
	// 평면 방정식: Z = PlayerReference.Z
	float tInitial = (PlayerReference.Z - WorldOriginInitial.Z) / WorldDirInitial.Z;
	FVector InitialWorldPos = WorldOriginInitial + tInitial * WorldDirInitial;

	float tCurrent = (PlayerReference.Z - WorldOriginCurrent.Z) / WorldDirCurrent.Z;
	FVector CurrentWorldPos = WorldOriginCurrent + tCurrent * WorldDirCurrent;

	// 두 점의 차이가 드래그 오프셋입니다.
	FVector DragOffset = CurrentWorldPos - InitialWorldPos;
	FVector NewIndicatorLocation = PlayerReference + DragOffset;

	// 최대 이동 범위 클램핑 (플레이어의 AttackIndicatorRange 사용)
	FVector Delta = NewIndicatorLocation - PlayerReference;
	float Distance = Delta.Size();
	float MaxDistance = 0.0f;
	if (PlayerCharacter)
	{
		MaxDistance = PlayerCharacter->GetAttackIndicatorRange();
	}
	if (Distance > MaxDistance)
	{
		Delta = Delta.GetSafeNormal() * MaxDistance;
		NewIndicatorLocation = PlayerReference + Delta;
	}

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
		if (PlayerCharacter && PlayerCharacter->UseAttackIndicator() && CurrentAttackIndicator)
		{
			FVector IndicatorLocation = CurrentAttackIndicator->GetActorLocation();
			FVector CharacterLocation = ControlledPawn->GetActorLocation();
			FVector DeltaVector = IndicatorLocation - CharacterLocation;
			float DragDistance = DeltaVector.Size();

			// 인디케이터 액터 파괴
			CurrentAttackIndicator->Destroy();
			CurrentAttackIndicator = nullptr;

			// 드래그 거리가 충분하면 해당 방향으로 공격
			if (DragDistance > 5.0f)
			{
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
			// 인디케이터 기능이 없을 경우: 터치 시작/종료 간의 드래그 거리에 따라 공격 방향 결정
			FVector2D ReleasePosition = InMouseEvent.GetScreenSpacePosition();
			FVector2D Delta = ReleasePosition - AttackButtonInitialPosition;
			if (Delta.SizeSquared() > 5.f)
			{
				float AngleRadians = FMath::Atan2(Delta.Y, Delta.X);
				float AttackAngleDegrees = FMath::RadiansToDegrees(AngleRadians);
				if (PlayerCharacter)
				{
					PlayerCharacter->AttackWithDirection(AttackAngleDegrees + 90);
				}
			}
			else
			{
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

