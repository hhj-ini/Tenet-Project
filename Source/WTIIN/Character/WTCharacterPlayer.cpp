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

// 네트워킹 관련 로직 위함
#include "Net/UnrealNetwork.h"

// 움직임 관리 로직 추가 위함
#include "GameFramework/CharacterMovementComponent.h"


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

	bCanAttack = true;
	bCanSkill = true;
}

void AWTCharacterPlayer::BeginPlay()
{
	Super::BeginPlay();

	SetCharacterControl(CurrentCharacterControlType);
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

// 리플리케이션 등록 함수
void AWTCharacterPlayer::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTCharacterPlayer, bCanSkill);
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
	// 공격 버튼이 눌렸으면 일반 회전 입력 무시
	/*if (AWTPlayerController* PC = Cast<AWTPlayerController>(GetController()))
	{
		if (PC->IsAttackButtonPressed())
		{
			return;
		}
	}*/

	FVector2D LookAxisVector = Value.Get<FVector2D>();
	AddControllerYawInput(LookAxisVector.X);
	AddControllerPitchInput(LookAxisVector.Y);
}

void AWTCharacterPlayer::TopMove(const FInputActionValue& Value)
{
	FVector2D MovementVector = Value.Get<FVector2D>();

	float InputSizeSquared = MovementVector.SquaredLength();
	float MovementVectorSize = 1.0f;
	float MovementVectorSizeSquared = MovementVector.SquaredLength();
	if (MovementVectorSizeSquared > 1.0f)
	{
		MovementVector.Normalize();
		MovementVectorSizeSquared = 1.0f;
	}
	else
	{
		MovementVectorSize = FMath::Sqrt(MovementVectorSizeSquared);
	}

	FVector MoveDirection = FVector(MovementVector.X, MovementVector.Y, 0.0f);
	GetController()->SetControlRotation(FRotationMatrix::MakeFromX(MoveDirection).Rotator());
	AddMovementInput(MoveDirection, MovementVectorSize);
}

void AWTCharacterPlayer::Attack()
{
	if (bCanAttack)
	{
		// 현재 컨트롤러의 회전값을 이용하여 공격 각도를 결정합니다.
		float AttackAngle = (Controller) ? Controller->GetControlRotation().Yaw : GetActorRotation().Yaw;
		AttackWithDirection(AttackAngle);		
	}
	
	//LinearProjectileAttack();
}

void AWTCharacterPlayer::AttackWithDirection(float AttackAngleDegrees)
{

	// 몽타주 재생 전, 캐릭터 회전을 드래그 방향으로 설정
	FRotator NewRotation = GetActorRotation();
	NewRotation.Yaw = AttackAngleDegrees;
	SetActorRotation(NewRotation);

	if (Stat->GetTotalStat().AttackTypeFlag == 0)
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("Attack"));
		ServerRPCAttack(NewRotation);
		Super::Attack();
	}
	else 
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("Projectile Attack"));
		ServerRPCProjectileAttack(NewRotation);
		Super::ProjectileAttack();
	}

	// 공격 몽타주를 재생합니다.

	// (옵션) 몽타주 노티파이나 타이머를 통해 몽타주가 끝난 후,
	// 다시 이동 입력에 따른 회전 모드로 전환하도록 처리할 수 있습니다.

}

void AWTCharacterPlayer::Skill()
{
	//if (bCanSkill)
	//{
	//	bCanSkill = false;
	//	//GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);
	//	ServerRPCSkill();
	//	//AWTCharacterBase::PlaySkillAnimation();
	//	
	//	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	//	if (AnimInstance && SkillActionMontage)
	//	{
	//		AnimInstance->StopAllMontages(0.0f);
	//		AnimInstance->Montage_Play(SkillActionMontage, 1.0f);
	//	}
	//}
	AWTCharacterBase::Skill();
	ServerRPCSkill();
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
bool AWTCharacterPlayer::ServerRPCAttack_Validate(FRotator NewRotation)
{
	return true;
}

void AWTCharacterPlayer::ServerRPCAttack_Implementation(FRotator NewRotation)
{
	SetActorRotation(NewRotation);
	Super::Attack();
}



//========================================================================================================================
// Skill Replication Section / 스킬 리플리케이션 섹션
//========================================================================================================================
bool AWTCharacterPlayer::ServerRPCSkill_Validate()
{
	return true;
}

void AWTCharacterPlayer::ServerRPCSkill_Implementation()
{
	Super::Skill();
	//bCanSkill = false;
	//FTimerHandle SkillAnimTimerHandle;
	//GetWorldTimerManager().SetTimer(SkillAnimTimerHandle, FTimerDelegate::CreateLambda([&] {
	//	
	//	bIsSkillCasting = false;
	//	GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);

	//	Super::StartSkillCooldown();
	//	}), SkillTime, false);

	//float CoolTime = Stat->GetTotalStat().SkillCooldown;
	//FTimerHandle SkillCoolDownTimerHandle;
	//GetWorldTimerManager().SetTimer(SkillCoolDownTimerHandle, FTimerDelegate::CreateLambda([&]
	//{
	//		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s : %s"), Log_GetFuncName, *GetName(), TEXT("CoolDownTimer Callback"));

	//	bCanSkill = true;
	//}), CoolTime, false);
}

//========================================================================================================================
// ProjectileAttack Replication Section / 프로젝타일 공격 리플리케이션 섹션
//========================================================================================================================
bool AWTCharacterPlayer::ServerRPCProjectileAttack_Validate(FRotator NewRotation)
{
	return true;
}

void AWTCharacterPlayer::ServerRPCProjectileAttack_Implementation(FRotator NewRotation)
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("Projectile Attack RPC"));
	SetActorRotation(NewRotation);
	AWTCharacterBase::ProjectileAttack();
}
