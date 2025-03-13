// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"
#include "Character/WTCharacterPlayer.h"
#include "Character/WTCharacterPlayerRanged.h"
#include "UI/WTHUDWidget.h"
#include "Actor/WTShowSkillRangeComponent.h"
#include "UI/WTAttackButton.h"
#include "UI/WTSkillButtonWidget.h"
#include "UI/WTSkillCooldownWidget.h"
#include "UI/WTTopBar.h"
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

	APawn* ControlledPawn = GetPawn();

	if (ControlledPawn)
	{
		AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
		// Ranged Character만 범위 보이기 기능 제공
		if (WTCharacter && WTCharacter->IsA(AWTCharacterPlayerRanged::StaticClass()))
		{
			ShowSkillRangeComponent->InitDecalComponent(WTCharacter->GetAttackRadius(), WTCharacter->GetAttackRange());
		}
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

		// 스킬 이벤트 바인딩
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
		AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
		if (WTCharacter)
		{
			WTCharacter->Attack();
		}
	}
}

void AWTPlayerController::OnAttackButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	AttackButtonInitialPosition = InMouseEvent.GetScreenSpacePosition();
	bIsAttackButtonPressed = true;
}


void AWTPlayerController::OnAttackButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bIsAttackButtonPressed)
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("OnAttackButtonDragged called"));
}

void AWTPlayerController::OnAttackButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	bIsAttackButtonPressed = false;

	FVector2D ReleasePosition = InMouseEvent.GetScreenSpacePosition();
	FVector2D Delta = ReleasePosition - AttackButtonInitialPosition;

	if (Delta.SizeSquared() > 5.f) // 임계값 조정
	{
		float AngleRadians = FMath::Atan2(Delta.Y, Delta.X);
		float AttackAngleDegrees = FMath::RadiansToDegrees(AngleRadians);

		APawn* ControlledPawn = GetPawn();
		if (ControlledPawn)
		{
			AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
			if (WTCharacter)
			{
				WTCharacter->AttackWithDirection(AttackAngleDegrees + 90); // 90도 각도 보정 (90도 돌아간 원인을 모르겠음)
			}
		}
	}
	else
	{
		Attack();
	}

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

			ShowSkillRangeComponent->ShowSkillRange();
		}

	}
}

void AWTPlayerController::OnSkillButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	SkillButtonInitialPosition = InMouseEvent.GetScreenSpacePosition();
	bIsSkillButtonPressed = true;
	ShowSkillRangeComponent->bIsActivated = true;
<<<<<<< HEAD
	ShowSkillRangeComponent->bIsActivated = true;
=======
>>>>>>> 7ead3d2059cc19df51b3aca53ac68275eee80807
}

void AWTPlayerController::OnSkillButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bIsSkillButtonPressed) return;
	UE_LOG(LogTemp, Log, TEXT("OnSkillButtonDragged called"));
}

void AWTPlayerController::OnSkillButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	bIsSkillButtonPressed = false;
	ShowSkillRangeComponent->bIsActivated = false;
	ShowSkillRangeComponent->HideSkillRange();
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
	}
	else
	{
		//UE_LOG(LogTemp, Log, TEXT("%s - %s"), TEXT("WTTopBarWidget is Null"), Log_GetLocalRole );
	}

	if (NewTime > 30.0f && NewTime <= 90.0f)
	{
		WTTopBarWidget->SetTimerTextColor(FLinearColor::Yellow);
	}
	else if (NewTime <= 30.0f)
	{
		WTTopBarWidget->SetTimerTextColor(FLinearColor::Red);
	}
}

