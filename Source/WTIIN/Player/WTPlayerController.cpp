// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerController.h"
#include "UI/WTHUDWidget.h"
#include "Character/WTCharacterPlayer.h"
#include "UI/WTAttackButton.h"
#include "UI/WTSkillButtonWidget.h"
#include "Actor/WTShowSkillRangeComponent.h"

#include "UI/WTSkillCooldownWidget.h"
#include "UI/WTTopBar.h"
#include "Blueprint/UserWidget.h"
#include "Game/WTGameState.h"
#include "WTIIN.h"

#include "Character/WTCharacterPlayer.h"
#include "UI/WTAttackButton.h"
#include "UI/WTSkillButtonWidget.h"
#include "Actor/WTShowSkillRangeComponent.h"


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

	// UI와 게임 입력을 동시에 허용하지만, 위젯에 포커스를 줘서 우선 처리되도록 함.
	// 위젯이 포커스를 가져가서 입력을 독점하기 때문에 회전과 이동이 동시에 안되서 주석처리함.
	//FInputModeGameAndUI InputMode;
	//if (AttackButtonWidget)
	//{
	//	InputMode.SetWidgetToFocus(AttackButtonWidget->TakeWidget());
	//}
	//InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	//SetInputMode(InputMode);
}


void AWTPlayerController::OnAttackButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bIsAttackButtonPressed)
	{
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("OnAttackButtonDragged called"));

	// 현재 터치 위치와 초기 터치 위치의 차이를 구함
	FVector2D CurrentPosition = InMouseEvent.GetScreenSpacePosition();
	FVector2D Delta = CurrentPosition - AttackButtonInitialPosition;

	// 드래그 벡터를 이용해 회전 각도 계산 (Atan2: Y, X 순서)
	float AngleRadians = FMath::Atan2(Delta.Y, Delta.X);
	float AngleDegrees = FMath::RadiansToDegrees(AngleRadians);

	// 캐릭터의 Yaw 회전을 업데이트 (Z축 회전)
	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn)
	{
		FRotator NewRotation = ControlledPawn->GetActorRotation();
		NewRotation.Yaw = AngleDegrees; // 또는 필요에 따라 추가 오프셋 조정
		ControlledPawn->SetActorRotation(NewRotation);
	}
}

void AWTPlayerController::OnAttackButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	// 공격 버튼 눌림 상태 해제
	bIsAttackButtonPressed = false;

	// 공격 버튼 위젯 전용 입력 모드에서 게임 입력 모드로 복귀
	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);

	// 버튼 해제 시, 현재 회전 상태에 맞춰 공격 실행
	Attack();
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

