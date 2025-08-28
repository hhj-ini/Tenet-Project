// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WTPlayerControllerBase.h"

#include "UI/WTAttackButton.h"
#include "UI/WTSkillButtonWidget.h"
#include "UI/WTMoveButtonWidget.h"
#include "UI/WTLoadingBeforeIngame.h"
#include "Components/CanvasPanelSlot.h" 

#include "Player/WTPlayerController.h"
#include "Character/WTCharacterPlayer.h"
#include "ActorIndicator/WTSkillRangeIndicator.h"

#include "Components/CapsuleComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"


AWTPlayerControllerBase::AWTPlayerControllerBase()
{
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

	static ConstructorHelpers::FClassFinder<UWTLoadingBeforeIngame> LoadingWidgetClassRef(TEXT("/Game/WTIIN/UI/WBP_LoadingBeforeIngame.WBP_LoadingBeforeIngame_C"));
	if (LoadingWidgetClassRef.Class)
	{
		WTLoadingWidgetClass = LoadingWidgetClassRef.Class;
	}
}

void AWTPlayerControllerBase::BeginPlay()
{
	Super::BeginPlay();

	if (IsLocalController())
	{
		FInputModeGameOnly GameOnlyInputMode;
		SetInputMode(GameOnlyInputMode);

		AttackButtonWidget = CreateWidget<UWTAttackButton>(this, AttackButtonClass);

		SkillButtonWidget = CreateWidget<UWTSkillButtonWidget>(this, SkillButtonClass);

		MoveButtonWidget = CreateWidget<UWTMoveButtonWidget>(this, MoveButtonClass);

		WTLoadingWidget = CreateWidget<UWTLoadingBeforeIngame>(this, WTLoadingWidgetClass);

		// 공격 버튼 바인딩
		AttackButtonWidget->OnAttackTouchStarted.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerControllerBase>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnAttackButtonPressed(InGeometry, InGestureEvent);
				}
			});


		AttackButtonWidget->OnAttackTouchMoved.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerControllerBase>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnAttackButtonDragged(InGeometry, InGestureEvent);
				}
			});


		AttackButtonWidget->OnAttackTouchEnded.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerControllerBase>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnAttackButtonReleased(InGeometry, InGestureEvent);
				}
			});

		// 스킬 버튼 바인딩
		SkillButtonWidget->OnSkillTouchStarted.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerControllerBase>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnSkillButtonPressed(InGeometry, InGestureEvent);
				}
			});

		SkillButtonWidget->OnSkillTouchMoved.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerControllerBase>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnSkillButtonDragged(InGeometry, InGestureEvent);
				}
			});

		SkillButtonWidget->OnSkillTouchEnded.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerControllerBase>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnSkillButtonReleased(InGeometry, InGestureEvent);
				}
			});

		// 움직임 버튼 바인딩
		MoveButtonWidget->OnMoveTouchStarted.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerControllerBase>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnMoveButtonPressed(InGeometry, InGestureEvent);
				}
			});

		MoveButtonWidget->OnMoveTouchMoved.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerControllerBase>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnMoveButtonDragged(InGeometry, InGestureEvent);
				}
			});

		MoveButtonWidget->OnMoveTouchEnded.AddLambda([WeakThis = TWeakObjectPtr<AWTPlayerControllerBase>(this)](const FGeometry& InGeometry, const FPointerEvent& InGestureEvent)
			{
				if (WeakThis.IsValid())
				{
					WeakThis->OnMoveButtonReleased(InGeometry, InGestureEvent);
				}
			});
	}

	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);

	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;
}

// 매 프레임마다 입력 재생
void AWTPlayerControllerBase::PlayerTick(float DeltaTime)
{
	APlayerController::PlayerTick(DeltaTime);

	if (bIsMoveButtonPressed && !CachedMoveOffset.IsNearlyZero())
	{
		ProcessMoveInput(CachedMoveOffset);
	}
}

// 실제 월드 방향 계산 & AddMovementInput
void AWTPlayerControllerBase::ProcessMoveInput(const FVector2D& Offset)
{
	// UI→월드 변환
	FVector WorldDir(-Offset.Y, Offset.X, 0.f);
	if (auto* P = Cast<AWTCharacterPlayer>(GetPawn()))
	{
		if (P->IsInvertInputEnabled())
			WorldDir *= -1.f;
	}

	if (!WorldDir.IsNearlyZero())
	{
		WorldDir.Normalize();

		// 컨트롤러 회전 갱신
		FRotator DesiredRot = FRotationMatrix::MakeFromX(WorldDir).Rotator();
		SetControlRotation(DesiredRot);

		// 항상 최대 속도로 이동
		if (APawn* MovePawn = GetPawn())
		{
			MovePawn->AddMovementInput(WorldDir, 1.0f);
		}
	}
}

void AWTPlayerControllerBase::SetAttackWidgetInput(bool NewState)
{
	if (!AttackButtonWidget)
	{
		UE_LOG(LogTemp, Warning, TEXT("SetAttackWidgetInput: AttackButtonWidget is nullptr"));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("SetAttackWidgetInput: %s"), NewState ? TEXT("Enable") : TEXT("Disable"));

	// 버튼 활성화/비활성화
	bIsAttackButtonPressed = false;
	AttackButtonWidget->SetIsEnabled(NewState);
}

void AWTPlayerControllerBase::SetSkillWidgetInput(bool NewState)
{
	if (!SkillButtonWidget) return;
	bIsSkillButtonPressed = false;
	SkillButtonWidget->SetIsEnabled(NewState);
}

void AWTPlayerControllerBase::SetMoveWidgetInput(bool NewState)
{
	if (!MoveButtonWidget) return;
	bIsMoveButtonPressed = false;
	MoveButtonWidget->SetIsEnabled(NewState);
}

void AWTPlayerControllerBase::SetControllerInput(bool NewState)
{
	SetAttackWidgetInput(NewState);
	SetSkillWidgetInput(NewState);
	SetMoveWidgetInput(NewState);
}

void AWTPlayerControllerBase::AddControllerToViewport()
{
	if (AttackButtonWidget) AttackButtonWidget->AddToViewport();
	if (SkillButtonWidget) SkillButtonWidget->AddToViewport();
	if (MoveButtonWidget) MoveButtonWidget->AddToViewport();
}

void AWTPlayerControllerBase::EndLoading()
{
	if (WTLoadingWidget)
	{
		WTLoadingWidget->WidgetEnd();
	}
}

//========================================================================================================================
// Attack Button Logic
//========================================================================================================================

void AWTPlayerControllerBase::Attack()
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

void AWTPlayerControllerBase::OnAttackButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	AttackButtonInitialPosition = InMouseEvent.GetScreenSpacePosition();
	bIsAttackButtonPressed = true;

	CachedAttackDragDelta = FVector2D::ZeroVector;

	// 1) Pawn과 캐릭터 캐스트
	APawn* ControlledPawn = GetPawn();
	AWTCharacterPlayer* PlayerCharacter = ControlledPawn ? Cast<AWTCharacterPlayer>(ControlledPawn) : nullptr;
	if (!PlayerCharacter)
	{
		// 캐스팅 실패 시 바로 리턴
		return;
	}

	// 2) 캡슐 컴포넌트 얻어오기
	UCapsuleComponent* CapsuleComp = PlayerCharacter->GetCapsuleComponent();
	if (!CapsuleComp)
	{
		UE_LOG(LogTemp, Warning, TEXT("OnAttackButtonPressed: CapsuleComp is nullptr"));
		return;
	}

	// 3) 분기 처리
	FVector CapsuleLocation = CapsuleComp->GetComponentLocation();
	float HalfHeight = CapsuleComp->GetScaledCapsuleHalfHeight();
	FVector FloorLocation = CapsuleLocation - FVector(0.f, 0.f, HalfHeight);

	const float SpawnYaw = PlayerCharacter->GetActorRotation().Yaw - 90.f;
	const FRotator SpawnRot(0.f, SpawnYaw, 0.f);

	if (PlayerCharacter->UseTargetIndicator())
	{
		// TargetIndicator 스폰
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		CurrentTargetIndicator = GetWorld()->SpawnActor<AWTTargetIndicator>(
			AWTTargetIndicator::StaticClass(),
			FloorLocation,
			FRotator::ZeroRotator,
			SpawnParams
		);
	}
	else
	{
		// AttackIndicator 스폰
		/*FActorSpawnParameters Params;
		Params.Owner = this;
		CurrentAttackIndicator = GetWorld()->SpawnActor<AWTAttackIndicator>(
			AWTAttackIndicator::StaticClass(),
			FloorLocation,
			SpawnRot,
			Params
		);
		CurrentAttackIndicator->InitIndicator(
			PlayerCharacter->GetIndicatorSpec(EWTIndicatorPurpose::Attack),
			PlayerCharacter,
			EWTIndicatorPurpose::Attack);*/
	}
}

void AWTPlayerControllerBase::OnAttackButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bIsAttackButtonPressed) return;

	if(!AttackButtonWidget || !AttackButtonWidget->AttackButtonBase)
		return;

	// 매 프레임 스크린 좌표를 먼저 받아오자
	FVector2D CurrentScreenPos = InMouseEvent.GetScreenSpacePosition();
	FVector2D DragDelta = FVector2D::ZeroVector;

	// 1) 매 프레임 터치된 스크린 좌표
	FVector2D ScreenPos = InMouseEvent.GetScreenSpacePosition();

	// 2) Base 이미지의 절대 기하 정보 가져오기
	const FGeometry& BaseGeom =
		AttackButtonWidget->AttackButtonBase->GetCachedGeometry();
	FVector2D AbsCenter = BaseGeom.GetAbsolutePosition()
		+ BaseGeom.GetAbsoluteSize() * 0.5f;

	// 3) 위젯 루트(AttackButtonWidget) 기하 정보
	const FGeometry& WidgetGeom =
		AttackButtonWidget->GetCachedGeometry();

	// 4) 스크린→위젯 로컬 좌표 변환
	FVector2D LocalTouch = WidgetGeom.AbsoluteToLocal(ScreenPos);
	FVector2D LocalCenter = WidgetGeom.AbsoluteToLocal(AbsCenter);
	DragDelta = LocalTouch - LocalCenter;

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

	CachedAttackDragDelta = DragDelta;

	// 플레이어의 기준 위치 (예: 액터의 중심)
	APawn* ControlledPawn = GetPawn();
	if (!ControlledPawn)
		return;

	AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	if (!PlayerCharacter)
		return;

	// 공격 불가면 각도/공격 모두 건드리지 말고 정리 후 종료
	if (!PlayerCharacter || !PlayerCharacter->CanAttack())
	{
		if (CurrentTargetIndicator) { CurrentTargetIndicator->Destroy(); CurrentTargetIndicator = nullptr; }
		if (CurrentAttackIndicator) { CurrentAttackIndicator->Destroy(); CurrentAttackIndicator = nullptr; }
		bIsAttackButtonPressed = false;
		CachedAttackDragDelta = FVector2D::ZeroVector;
		return;
	}

	FVector PlayerBaseLocation = PlayerCharacter->GetActorLocation();

	// 어택 인디케이터가 없으면 생성
	if (!CurrentAttackIndicator)
	{
		if (PlayerCharacter && !PlayerCharacter->UseTargetIndicator())
		{
			// 캡슐 하단 위치 계산
			FVector Base = PlayerCharacter->GetCapsuleComponent()->GetComponentLocation()
				- FVector(0, 0, PlayerCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());

			// 드래그가 거의 없으면 Look 방향 사용
			float Yaw = WorldDragDir.IsNearlyZero()
				? PlayerCharacter->GetActorForwardVector().Rotation().Yaw
				: WorldDragDir.Rotation().Yaw;

			FActorSpawnParameters Params;
			Params.Owner = this;
			CurrentAttackIndicator = GetWorld()->SpawnActor<AWTAttackIndicator>(
				AWTAttackIndicator::StaticClass(),
				Base,
				FRotator(0.f, Yaw, 0.f),
				Params
			);
			CurrentAttackIndicator->InitIndicator(
				PlayerCharacter->GetIndicatorSpec(EWTIndicatorPurpose::Attack),
				PlayerCharacter,
				EWTIndicatorPurpose::Attack
			);
		}
	}

	// 타겟 인디케이터 업데이트
	if (CurrentTargetIndicator)
	{
		// AttackRange 보다 살짝 작은 값 적용 (예: 95%)
		float MaxWorldOffset = PlayerCharacter->GetTargetIndicatorRange();
		float AdjustedMaxWorldOffset = MaxWorldOffset * 0.95f;
		FVector WorldOffset = WorldDragDir * (Ratio * AdjustedMaxWorldOffset);

		FVector NewIndicatorLocation = PlayerBaseLocation + WorldOffset;
		CurrentTargetIndicator->UpdateLocation(NewIndicatorLocation);
	}

	// 어텍 인디케이터 업데이트
	if (CurrentAttackIndicator)
	{
		float Yaw = FMath::RadiansToDegrees(FMath::Atan2(DragDelta.Y, DragDelta.X));

		auto* Char = Cast<AWTCharacterBase>(GetPawn());
		FVector Base = Char->GetCapsuleComponent()->GetComponentLocation() -
			FVector(0, 0, Char->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());

		CurrentAttackIndicator->UpdateIndicator(Base, Yaw);
	}
}

void AWTPlayerControllerBase::OnAttackButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	bIsAttackButtonPressed = false;

	APawn* ControlledPawn = GetPawn();
	if (ControlledPawn)
	{
		AWTCharacterPlayer* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);

		if (!PlayerCharacter || !PlayerCharacter->CanAttack())
		{
			if (CurrentTargetIndicator) { CurrentTargetIndicator->Destroy(); CurrentTargetIndicator = nullptr; }
			if (CurrentAttackIndicator) { CurrentAttackIndicator->Destroy(); CurrentAttackIndicator = nullptr; }
			bIsAttackButtonPressed = false;
			// 입력 모드 복구가 필요하면 여기서
			return;
		}

		// 인디케이터 기능 사용 시
		if (ControlledPawn->IsValidLowLevel() && CurrentTargetIndicator)
		{
			// 어택 인디케이터의 최종 위치를 저장
			FinalTargetIndicatorLocation = CurrentTargetIndicator->GetActorLocation();

			UE_LOG(LogTemp, Warning, TEXT("FinalAttackIndicatorLocation saved: %s"), *FinalTargetIndicatorLocation.ToString());

			// 인디케이터 액터 파괴
			if (CurrentTargetIndicator) {
				CurrentTargetIndicator->Destroy();
				CurrentTargetIndicator = nullptr;
			}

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
			// 일반 인디케이터 기능처리
			FVector2D Delta = CachedAttackDragDelta;

			// 현재 컨트롤되는 캐릭터가 bInvertInput 상태이면 Delta 반전
			AWTCharacterPlayer* InputInvertPlayer = Cast<AWTCharacterPlayer>(GetPawn());
			if (InputInvertPlayer && InputInvertPlayer->IsInvertInputEnabled())
			{
				//Delta *= -1.0f;
			}

			// 인디케이터 액터 파괴
			if (CurrentAttackIndicator)
			{
				CurrentAttackIndicator->Destroy();
				CurrentAttackIndicator = nullptr;
			}

			if (Delta.SizeSquared() > FMath::Square(5.0f)) // 임계값 조정
			{
				float Deg = FMath::RadiansToDegrees(FMath::Atan2(Delta.Y, Delta.X));

				if (AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(GetPawn()))
				{
					if (WTCharacter->CanAttack())
					{
						FRotator NewRot(0.0f, Deg + 90.f, 0.0f);
						PlayerCharacter->SetActorRotation(NewRot);
						PlayerCharacter->GetController()->SetControlRotation(NewRot);

						WTCharacter->AttackWithDirection(Deg + 90.f); // 90도 각도 보정
					}
				}
			}
			else
			{
				// 공통 로직에서 잔체 인디케이터 액터 명시적 파괴
				if (CurrentAttackIndicator)
				{
					CurrentAttackIndicator->Destroy();
					CurrentAttackIndicator = nullptr;
				}

				if (CurrentSkillIndicator)
				{
					CurrentSkillIndicator->Destroy();
					CurrentSkillIndicator = nullptr;
				}

				if (CurrentTargetIndicator)
				{
					CurrentTargetIndicator->Destroy();
					CurrentTargetIndicator = nullptr;
				}

				// 클릭만 했을 때 처리
				if (PlayerCharacter->CanAttack())
				{
					PlayerCharacter->Attack();
				}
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

void AWTPlayerControllerBase::Skill()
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

void AWTPlayerControllerBase::OnSkillButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	SkillButtonInitialPosition = InMouseEvent.GetScreenSpacePosition();
	bIsSkillButtonPressed = true;

	CachedSkillDragDelta = FVector2D::ZeroVector;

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
		//if (WTCharacter->UseSkillAttackIndicator())
		//{
		//	// 캡슐 바닥 위치 계산 (Attack 버튼 때와 동일)
		//	UCapsuleComponent* Capsule = WTCharacter->GetCapsuleComponent();
		//	FVector FloorLoc = Capsule->GetComponentLocation() - FVector(0, 0, Capsule->GetScaledCapsuleHalfHeight());

		//	const float SpawnYaw = WTCharacter->GetActorRotation().Yaw - 90.f;
		//	const FRotator SpawnRot(0.f, SpawnYaw, 0.f);

		//	FActorSpawnParameters Params; Params.Owner = this;
		//	CurrentAttackIndicator = GetWorld()->SpawnActor<AWTAttackIndicator>(
		//		AWTAttackIndicator::StaticClass(), FloorLoc, SpawnRot, Params);

		//	if (CurrentAttackIndicator)
		//	{
		//		CurrentAttackIndicator->InitIndicator(
		//			WTCharacter->GetIndicatorSpec(EWTIndicatorPurpose::Skill),
		//			WTCharacter,
		//			EWTIndicatorPurpose::Skill);
		//	}
		//}
	}

	bIsSkillButtonPressed = true;
}

void AWTPlayerControllerBase::OnSkillButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	if (!bIsSkillButtonPressed)
		return;

	if (!SkillButtonWidget || !SkillButtonWidget->SkillButtonBase)
		return;

	APawn* ControlledPawn = GetPawn();
	AWTCharacterPlayer* WTCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);

	if (!WTCharacter->CanCastSkillNow())
	{
		// 회전/캐시/서버RPC 모두 금지
		if (CurrentSkillIndicator) { CurrentSkillIndicator->Destroy();  CurrentSkillIndicator = nullptr; }
		if (CurrentPortalIndicator) { CurrentPortalIndicator->Destroy(); CurrentPortalIndicator = nullptr; }
		if (CurrentAttackIndicator) { CurrentAttackIndicator->Destroy(); CurrentAttackIndicator = nullptr; }
		return; // 종료 (어떤 회전도 하지 않음)
	}

	// ① 매 프레임 스크린 좌표를 먼저 받아오자
	FVector2D CurrentScreenPos = InMouseEvent.GetScreenSpacePosition();
	FVector2D DragDelta = FVector2D::ZeroVector;

	// 1) 매 프레임 터치된 스크린 좌표
	FVector2D ScreenPos = InMouseEvent.GetScreenSpacePosition();

	// 2) Base 이미지의 절대 기하 정보 가져오기
	const FGeometry& BaseGeom =
		SkillButtonWidget->SkillButtonBase->GetCachedGeometry();
	FVector2D AbsCenter = BaseGeom.GetAbsolutePosition()
		+ BaseGeom.GetAbsoluteSize() * 0.5f;

	// 3) 위젯 루트(SkillButtonWidget) 기하 정보
	const FGeometry& WidgetGeom =
		SkillButtonWidget->GetCachedGeometry();

	// 4) 스크린→위젯 로컬 좌표 변환
	FVector2D LocalTouch = WidgetGeom.AbsoluteToLocal(ScreenPos);
	FVector2D LocalCenter = WidgetGeom.AbsoluteToLocal(AbsCenter);
	DragDelta = LocalTouch - LocalCenter;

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

	// 드래그 Δ가 최종 확정된 시점에 저장
	CachedSkillDragDelta = DragDelta;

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

	if (!CurrentAttackIndicator)
	{
		if (WTCharacter && WTCharacter->UseSkillAttackIndicator())
		{
			// 캡슐 하단 위치 계산
			FVector Base = WTCharacter->GetCapsuleComponent()->GetComponentLocation()
				- FVector(0, 0, WTCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());

			// 드래그가 거의 없으면 Look 방향 사용
			float Yaw = WorldDir.IsNearlyZero()
				? WTCharacter->GetActorForwardVector().Rotation().Yaw
				: WorldDir.Rotation().Yaw;

			FActorSpawnParameters Params;
			Params.Owner = this;
			CurrentAttackIndicator = GetWorld()->SpawnActor<AWTAttackIndicator>(
				AWTAttackIndicator::StaticClass(),
				Base,
				FRotator(0.f, Yaw, 0.f),
				Params
			);

			CurrentAttackIndicator->InitIndicator(
				WTCharacter->GetIndicatorSpec(EWTIndicatorPurpose::Skill),
				WTCharacter,
				EWTIndicatorPurpose::Skill
			);
		}
	}

	if (CurrentAttackIndicator && WTCharacter->UseSkillAttackIndicator())
	{
		// 드래그 방향으로 각도 계산 (UI Δ기준과 동일 로직)
		float Deg = FMath::RadiansToDegrees(FMath::Atan2(DragDelta.Y, DragDelta.X));
		// AttackIndicator는 Yaw만 필요. 필요 시 +90 보정
		float YawForIndicator = Deg + 0.f; // +90 보정 제거

		FVector OwnerBase = WTCharacter->GetCapsuleComponent()->GetComponentLocation()
			- FVector(0, 0, WTCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());

		CurrentAttackIndicator->UpdateIndicator(OwnerBase, YawForIndicator);
	}
}

void AWTPlayerControllerBase::OnSkillButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	UE_LOG(LogTemp, Warning, TEXT("OnSkillButtonReleased"));

	// Dragging을 거치지않은 경우 예외 처리
	if (!bIsSkillButtonPressed) return;
	bIsSkillButtonPressed = false;

	// 컨트롤 중인 캐릭터 가져오기
	APawn* ControlledPawn = GetPawn();
	auto* PlayerCharacter = Cast<AWTCharacterPlayer>(ControlledPawn);
	if (!PlayerCharacter) return;

	if (!PlayerCharacter->CanCastSkillNow())
	{
		// 회전/캐시/서버RPC 모두 금지
		if (CurrentSkillIndicator) { CurrentSkillIndicator->Destroy();  CurrentSkillIndicator = nullptr; }
		if (CurrentPortalIndicator) { CurrentPortalIndicator->Destroy(); CurrentPortalIndicator = nullptr; }
		if (CurrentAttackIndicator) { CurrentAttackIndicator->Destroy(); CurrentAttackIndicator = nullptr; }
		return; // 종료 (어떤 회전도 하지 않음)
	}

	// 2. 스킬 인디케이터 + 드래그 방식 처리 (디센트, 매드)
	if (PlayerCharacter->IsUsingSkillIndicator()) 
	{
		// 드래그로 결정된 위치 가져오기
		FVector FinalSkillIndicatorLocation = CurrentSkillIndicator->GetActorLocation();

		// 스킬 생성 위치를 바라보도록 회전 
		FVector StartLoc = PlayerCharacter->GetActorLocation();
		FVector TargetLoc = FinalSkillIndicatorLocation;
		TargetLoc.Z = StartLoc.Z;
		FRotator R = UKismetMathLibrary::FindLookAtRotation(StartLoc, TargetLoc);
		R.Pitch = 0;
		R.Roll = 0;
		PlayerCharacter->SetActorRotation(R);

		UE_LOG(LogTemp, Warning, TEXT("R : %s"), *R.ToString());

		CachedSkillRemote = FinalSkillIndicatorLocation;
		ServerRPCSetCachedSkillRemote(FinalSkillIndicatorLocation);

		// 인디케이터 제거
		CurrentSkillIndicator->Destroy();
		CurrentSkillIndicator = nullptr;
	}
	else if (PlayerCharacter->IsUsingPortalIndicator())	// 포스 전용
	{
		AWTPortalIndicator* Portal = CurrentPortalIndicator.Get(); // TObjectPtr이면 .Get()
		if (!IsValid(Portal))
		{
			UE_LOG(LogTemp, Warning, TEXT("OnSkillButtonReleased: PortalIndicator is invalid or already destroyed."));
			CurrentPortalIndicator = nullptr;
			return; // 안전 탈출
		}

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
			R.Pitch = 0;
			R.Roll = 0;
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
		// 1) 저장된 Δ 꺼내오기
		FVector2D DragDelta = CachedSkillDragDelta;

		// 2) 입력 반전 처리
		if (PlayerCharacter->IsInvertInputEnabled())
		{
			// DragDelta *= -1.0f;
		}

		// 3) 충분히 드래그했으면 방향 적용
		if (DragDelta.SizeSquared() > FMath::Square(5.0f))
		{
			float Deg = FMath::RadiansToDegrees(FMath::Atan2(DragDelta.Y, DragDelta.X));
			FRotator NewRot(0.0f, Deg + 90.f, 0.0f);

			PlayerCharacter->SetActorRotation(NewRot);
			PlayerCharacter->GetController()->SetControlRotation(NewRot);

			// 서버 동기화
			CachedSkillRemote = FVector(0.f, 0.f, Deg + 90.f);
			ServerRPCSetCachedSkillRemote(CachedSkillRemote);

			if (CurrentAttackIndicator)
			{
				CurrentAttackIndicator->Destroy();
				CurrentAttackIndicator = nullptr;
			}
			UE_LOG(LogTemp, Warning, TEXT("Skill Direction: %.1f°"), Deg);
		}
		else
		{	
			// 남아있는 인디케이터 있으면 삭제 처리 직전에 추가
			if (CurrentAttackIndicator)
			{
				CurrentAttackIndicator->Destroy();
				CurrentAttackIndicator = nullptr;
			}

			// 순수 탭(드래그 없음): 캐릭터가 현재 바라보는 방향을 서버에 동기화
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

void AWTPlayerControllerBase::ServerRPCSetCachedSkillRemote_Implementation(FVector_NetQuantize NewRotation)
{
	CachedSkillRemote = NewRotation;
	UE_LOG(LogTemp, Warning, TEXT("ServerRPCSetCachedSkillRotation_Implementation (Server)- Controller CachedSkillRotation set to: %s"), *CachedSkillRemote.ToString());
}

//========================================================================================================================
// Move Button Logic
//========================================================================================================================

void AWTPlayerControllerBase::OnMoveButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
{
	// 터치 시작 시 이동 입력 활성화 플래그
	bIsMoveButtonPressed = true;
}

void AWTPlayerControllerBase::OnMoveButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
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

void AWTPlayerControllerBase::OnMoveButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent)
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

void AWTPlayerControllerBase::SetTopBarImage()
{
}

void AWTPlayerControllerBase::UpdateTeamScore(uint8 RedTeamScore, uint8 BlueTeamScore)
{
}

void AWTPlayerControllerBase::SetCharacterSelectButton(uint8 InButtonState, class AWTPlayerState* InWTPlayerState)
{
}

void AWTPlayerControllerBase::UpdateSelectCharacterRemainingTime(float InNewTime)
{
}

void AWTPlayerControllerBase::UpdateSelectCharacterConfirmedImage(APlayerState* InPlayerState)
{
}

void AWTPlayerControllerBase::ShowResultWidget(bool InResult)
{
}