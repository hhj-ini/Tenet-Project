// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterPlayer.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputMappingContext.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "WTCharacterControlData.h"
#include "WTIIN.h"
#include "UI/WTHUDWidget.h"
#include "Player/WTPlayerController.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Game/WTPlayerState.h"

// 움직임 관리 로직 추가 위함
#include "GameFramework/CharacterMovementComponent.h"

// 게임모드에서 사망 스코어 관리하는 로직 추가 위함
#include "GameFramework/GameStateBase.h"
#include "Interface/WTGameInterface.h"


AWTCharacterPlayer::AWTCharacterPlayer()
{
	// Camera
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Input
	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionJumpRef(TEXT("/Script/EnhancedInput.InputAction'/Game/WTIIN/Input/Actions/IA_Jump.IA_Jump'"));
	if (nullptr != InputActionJumpRef.Object)
	{
		JumpAction = InputActionJumpRef.Object;
	} 

	static ConstructorHelpers::FObjectFinder<UInputAction> InputChangeActionControlRef(TEXT("/Script/EnhancedInput.InputAction'/Game/WTIIN/Input/Actions/IA_ChangeControl.IA_ChangeControl'"));
	if (nullptr != InputChangeActionControlRef.Object)
	{
		ChangeControlAction = InputChangeActionControlRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionShoulderMoveRef(TEXT("/Script/EnhancedInput.InputAction'/Game/WTIIN/Input/Actions/IA_ShoulderMove.IA_ShoulderMove'"));
	if (nullptr != InputActionShoulderMoveRef.Object)
	{
		ShoulderMoveAction = InputActionShoulderMoveRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionShoulderLookRef(TEXT("/Script/EnhancedInput.InputAction'/Game/WTIIN/Input/Actions/IA_ShoulderLook.IA_ShoulderLook'"));
	if (nullptr != InputActionShoulderLookRef.Object)
	{
		ShoulderLookAction = InputActionShoulderLookRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionTopMoveRef(TEXT("/Script/EnhancedInput.InputAction'/Game/WTIIN/Input/Actions/IA_TopMove.IA_TopMove'"));
	if (nullptr != InputActionTopMoveRef.Object)
	{
		TopMoveAction = InputActionTopMoveRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionAttackRef(TEXT("/Script/EnhancedInput.InputAction'/Game/WTIIN/Input/Actions/IA_Attack.IA_Attack'"));
	if (nullptr != InputActionAttackRef.Object)
	{
		AttackAction = InputActionAttackRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UInputAction> InputActionSkillRef(TEXT("/Script/EnhancedInput.InputAction'/Game/WTIIN/Input/Actions/IA_Skill.IA_Skill'"));
	if (nullptr != InputActionSkillRef.Object)
	{
		SkillAction = InputActionSkillRef.Object;
	}

	CurrentCharacterControlType = ECharacterControlType::Top;
}

void AWTCharacterPlayer::BeginPlay()
{
	Super::BeginPlay();

	// 플레이어의 초기 Yaw를 통해 입력 보정 여부 결정
	float CurrentYaw = GetActorRotation().Yaw;
	// 예를 들어 0와 180도의 차이가 90도보다 크면 180도 스폰이라고 판단
	bInvertInput = (FMath::Abs(FMath::FindDeltaAngleDegrees(CurrentYaw, 0.0f)) > 90.0f);

	SetCharacterControl(CurrentCharacterControlType);

	SetTeamCollisionPreset();

	// Top 모드일 경우 카메라 Detach (회전 보정은 여기서는 따로 하지 않음)
	if (CurrentCharacterControlType == ECharacterControlType::Top)
	{
		FollowCamera->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
	}
}

void AWTCharacterPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CurrentCharacterControlType == ECharacterControlType::Top && bVerticalFollowOnly)
	{
		// 플레이어의 현재 위치를 가져옴
		FVector PlayerPos = GetActorLocation();

		// 현재 데이터 에셋에서 Top 모드 카메라 X/Z 오프셋 값을 참조하여 사용
		// 주의: CharacterControlData는 모드 전환 시 설정된 최신 데이터 에셋
		UWTCharacterControlData* CurrentControlData = CharacterControlManager[CurrentCharacterControlType];
		float CameraXOffest = CurrentControlData->TopCameraXOffset;
		if (bInvertInput)
		{
			CameraXOffest = -CameraXOffest;
		}

		float RawCameraX = PlayerPos.X + CameraXOffest;

		// bInvertInput에 따라 다른 경계값을 사용할 수 있도록 보정
		float EffectiveMapMinX = -1500.0f;
		float EffectiveMapMaxX = 1000.0f;
		if (bInvertInput)
		{
			EffectiveMapMinX = -1000.0f;
			EffectiveMapMaxX = 1500.0f;
		}

		float ClampedCameraX = FMath::Clamp(RawCameraX, EffectiveMapMinX, EffectiveMapMaxX);

		FVector NewCamPos;
		NewCamPos.X = ClampedCameraX;
		NewCamPos.Y = FixedHorizontalCoordinate;
		NewCamPos.Z = PlayerPos.Z + CurrentControlData->TopCameraZOffset;

		FollowCamera->SetWorldLocation(NewCamPos);
	}

}

void AWTCharacterPlayer::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);

	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
	EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	EnhancedInputComponent->BindAction(ChangeControlAction, ETriggerEvent::Triggered, this, &AWTCharacterPlayer::ChangeCharacterControl);
	EnhancedInputComponent->BindAction(ShoulderMoveAction, ETriggerEvent::Triggered, this, &AWTCharacterPlayer::ShoulderMove);
	EnhancedInputComponent->BindAction(ShoulderLookAction, ETriggerEvent::Triggered, this, &AWTCharacterPlayer::ShoulderLook);
	EnhancedInputComponent->BindAction(TopMoveAction, ETriggerEvent::Triggered, this, &AWTCharacterPlayer::TopMove);
	EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &AWTCharacterPlayer::Attack);
	EnhancedInputComponent->BindAction(SkillAction, ETriggerEvent::Triggered, this, &AWTCharacterPlayer::Skill);
}

void AWTCharacterPlayer::ChangeCharacterControl()
{
	if (CurrentCharacterControlType == ECharacterControlType::Top)
	{
		SetCharacterControl(ECharacterControlType::Shoulder);
	}
	else if (CurrentCharacterControlType == ECharacterControlType::Shoulder)
	{
		SetCharacterControl(ECharacterControlType::Top);
	}
}

void AWTCharacterPlayer::SetCharacterControl(ECharacterControlType NewCharacterControlType)
{
	if (!IsLocallyControlled())
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s %s"), Log_GetFuncName, TEXT("- IsLocallyControlled is false"));
		return;
	}

	UWTCharacterControlData* NewCharacterControl = CharacterControlManager[NewCharacterControlType];
	check(NewCharacterControl);

	SetCharacterControlData(NewCharacterControl);

	APlayerController* PlayerController = CastChecked<APlayerController>(GetController());
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
	{
		Subsystem->ClearAllMappings();
		UInputMappingContext* NewMappingContext = NewCharacterControl->InputMappingContext;
		if (NewMappingContext)
		{
			Subsystem->AddMappingContext(NewMappingContext, 0);
		}
	}  

	// 컨트롤 타입에 따라 SpringArm의 Attach / Detach 처리
	if (NewCharacterControlType == ECharacterControlType::Top)
	{
		// Top 모드일 경우, SpringArm의 자동 업데이트 영향 없이 직접 위치 제어를 위해 Detach
		FollowCamera->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);

		// bInvertInput이 true라면, 추가적으로 180도 회전을 적용할 수도 있습니다.
		FRotator TopViewRotation = NewCharacterControl->TopViewRotation;
		if (bInvertInput)
		{
			TopViewRotation.Yaw += 180.f;
		}

		// 데이터 에셋에 등록된 Top 모드 뷰 회전 값 사용
		FollowCamera->SetWorldRotation(TopViewRotation);
	}
	else if (NewCharacterControlType == ECharacterControlType::Shoulder)
	{
		// Shoulder 모드일 경우, SpringArm의 자동 기능을 이용하기 위해 재부착
		FollowCamera->AttachToComponent(CameraBoom, FAttachmentTransformRules::SnapToTargetNotIncludingScale, USpringArmComponent::SocketName);
	}

	CurrentCharacterControlType = NewCharacterControlType;
}

void AWTCharacterPlayer::SetCharacterControlData(const UWTCharacterControlData* CharacterControlData)
{
	Super::SetCharacterControlData(CharacterControlData);

	CameraBoom->TargetArmLength = CharacterControlData->TargetArmLength;
	CameraBoom->SetRelativeRotation(CharacterControlData->RelativeRotation);
	CameraBoom->bUsePawnControlRotation = CharacterControlData->bUsePawnControlRotation;
	CameraBoom->bInheritPitch = CharacterControlData->bInheritPitch;
	CameraBoom->bInheritYaw = CharacterControlData->bInheritYaw;
	CameraBoom->bInheritRoll = CharacterControlData->bInheritRoll;
	CameraBoom->bDoCollisionTest = CharacterControlData->bDoCollisionTest;

	if (CharacterControlData->bVerticalFollowOnly)
	{
		// TopMode일 때, FixedHorizontalCoordinate을 내부 변수에 저장
		FixedHorizontalCoordinate = CharacterControlData->FixedHorizontalCoordinate;
		bVerticalFollowOnly = true;
	}
	else
	{
		// Top 모드인데 bVerticalFollowOnly가 false인 경우 명시적으로 설정
		if (CurrentCharacterControlType == ECharacterControlType::Top)
		{
			UE_LOG(LogTemp, Warning, TEXT("In Top mode, bVerticalFollowOnly must always be true."));
			FixedHorizontalCoordinate = CharacterControlData->FixedHorizontalCoordinate;
			bVerticalFollowOnly = true;
		}
		else
		{
			// Shoulder Mode
			bVerticalFollowOnly = false;
		}
	}
}

void AWTCharacterPlayer::ShoulderMove(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, MovementVector.X);
	AddMovementInput(RightDirection, MovementVector.Y);
}

void AWTCharacterPlayer::ShoulderLook(const FInputActionValue& Value)
{
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void AWTCharacterPlayer::TopMove(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	// 만약 180도 스폰되어 입력이 반전되어야 한다면, 입력 벡터 반전
	if (bInvertInput)
	{
		MovementVector *= -1;
	}

	float MovementVectorSize = MovementVector.Size();
	if (MovementVectorSize > 1.0f)
	{
		MovementVector.Normalize();
		MovementVectorSize = 1.0f;
	}

	FVector MoveDirection = FVector(MovementVector.X, MovementVector.Y, 0.0f);

	FRotator InputRotation = FRotationMatrix::MakeFromX(MoveDirection).Rotator();

	GetController()->SetControlRotation(InputRotation);
	AddMovementInput(MoveDirection, MovementVectorSize);
}

//========================================================================================================================
// Player Logic
//========================================================================================================================

void AWTCharacterPlayer::Attack()
{
	if (bCanAttack)
	{
		// 현재 컨트롤러의 회전값을 이용하여 공격 각도를 결정합니다.
		float AttackAngle = (Controller) ? Controller->GetControlRotation().Yaw : GetActorRotation().Yaw;
		AttackWithDirection(AttackAngle);
	}
}

void AWTCharacterPlayer::AttackWithDirection(float AttackAngleDegrees)
{

	// 몽타주 재생 전, 캐릭터 회전을 드래그 방향으로 설정
	FRotator NewRotation = GetActorRotation();
	NewRotation.Yaw = AttackAngleDegrees;
	SetActorRotation(NewRotation);
	float CurrentTime = GetWorld()->GetTimeSeconds();
	ServerRPCAttack(NewRotation, CurrentTime);
	Super::Attack();

	// 공격 몽타주를 재생합니다.

	// (옵션) 몽타주 노티파이나 타이머를 통해 몽타주가 끝난 후,
	// 다시 이동 입력에 따른 회전 모드로 전환하도록 처리할 수 있습니다.

}

float AWTCharacterPlayer::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{	// NPC 에서는 스코어 추가 안하기 위해서 CharacterPlayer 에서 구현. 
	const float ReturnDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (Stat->GetCurrentHp() < KINDA_SMALL_NUMBER)
	{
		IWTGameInterface* WTGameMode = GetWorld()->GetAuthGameMode<IWTGameInterface>();
		if (WTGameMode)
		{
			APawn* CauserPawn = Cast<APawn>(DamageCauser);
			WTGameMode->OnPlayerKilled(EventInstigator, GetController(), CauserPawn);
		}
	}

	return ReturnDamage;
}

void AWTCharacterPlayer::Skill()
{
	AWTCharacterBase::Skill();
	//ServerRPCSkill();
}

void AWTCharacterPlayer::Skill(FVector CastLocation)
{
	AWTCharacterBase::Skill(CastLocation);
	//ServerRPCSkill();
}

void AWTCharacterPlayer::SetupHUDWidget(UWTHUDWidget* InHUDWidget)
{
	if (InHUDWidget)
	{
		InHUDWidget->UpdateStat(Stat->GetBaseStat(), Stat->GetModifierStat());
		InHUDWidget->UpdateHpBar(Stat->GetCurrentHp());
		InHUDWidget->UpdateEnergyBar(Stat->GetCurrentEnergy());
		   
		Stat->OnStatChanged.AddUObject(InHUDWidget, &UWTHUDWidget::UpdateStat);
		Stat->OnHpChanged.AddUObject(InHUDWidget, &UWTHUDWidget::UpdateHpBar);
			Stat->OnEnergyChanged.AddUObject(InHUDWidget, &UWTHUDWidget::UpdateEnergyBar);

	}
}

//========================================================================================================================
// Attack Replication Section / 공격 리플리케이션 섹션
//========================================================================================================================

bool AWTCharacterPlayer::ServerRPCAttack_Validate(FRotator NewRotation, float AttackTime)
{
	if (LastAttackTime <= 0.0f)
	{
		return true;
	}
	float ServerClientDiffTime = GetWorld()->GetTimeSeconds() - AttackTime;
	float AttackDiffTime = LastAttackTime - AttackTime + ServerClientDiffTime;	// 서버와 클라이언트 지연 시간을 보정.
	LastAttackTime = GetWorld()->GetTimeSeconds();
	if (AttackDiffTime <= Stat->GetTotalStat().AttackDelay)
	{
		UE_LOG(LogTemp, Log, TEXT("ServerRPC Validate false"));
	}
	return AttackDiffTime > Stat->GetTotalStat().AttackDelay;
}

void AWTCharacterPlayer::ServerRPCAttack_Implementation(FRotator NewRotation, float AttackTime)
{
	SetActorRotation(NewRotation);
	Super::Attack();
}
