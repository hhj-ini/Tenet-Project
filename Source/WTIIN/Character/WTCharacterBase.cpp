// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterBase.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "WTCharacterControlData.h"
#include "ActorProjectile/WTProjectileLinear.h"
#include "ActorProjectile/WTProjectileDescent.h"
#include "ActorSkill/WTSkillArea.h"
#include "Animation/AnimMontage.h"
#include "WTComboActionData.h"
#include "Physics/WTCollision.h"
#include "Engine/DamageEvents.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "UI/WTWidgetComponent.h"
#include "UI/WTHpBarWidget.h"
#include "UI/WTEnergyBarWidget.h"
#include "Interface/WTProjectileInterface.h"
#include "EnhancedInputComponent.h"

#include "Engine/Engine.h"
#include "EngineUtils.h"	// Ranged - for 사용
#include "WTIIN.h"			// 로그

// 리플리케이션 등록 매크로
#include "Net/UnrealNetwork.h"

// 쿨타임위젯
#include "UI/WTSkillCooldownWidget.h"

// 
#include "GameFramework/GameStateBase.h"



// Sets default values
AWTCharacterBase::AWTCharacterBase()
{
	// Pawn
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
	GetCapsuleComponent()->SetCollisionProfileName(CPROFILE_ABCAPSULE);

	// Movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->JumpZVelocity = 700.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	// Mesh
	GetMesh()->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, -100.0f), FRotator(0.0f, -90.0f, 0.0f));
	GetMesh()->SetAnimationMode(EAnimationMode::AnimationBlueprint);
	GetMesh()->SetCollisionProfileName(TEXT("NoCollision"));

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/InfinityBladeWarriors/Character/CompleteCharacters/SK_CharM_Cardboard.SK_CharM_Cardboard'"));
	if (CharacterMeshRef.Object)
	{
		GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
	}

	static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Game/WTIIN/Animation/ABP_WTCharacter.ABP_WTCharacter_C"));
	if (AnimInstanceClassRef.Class)
	{
		GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
	}

	static ConstructorHelpers::FObjectFinder<UWTCharacterControlData> ShoulderDataRef(TEXT("/Script/WTIIN.WTCharacterControlData'/Game/WTIIN/CharacterControl/ABC_Shoulder.ABC_Shoulder'"));
	if (ShoulderDataRef.Object)
	{
		CharacterControlManager.Add(ECharacterControlType::Shoulder, ShoulderDataRef.Object);
	}

	static ConstructorHelpers::FObjectFinder<UWTCharacterControlData> TopDataRef(TEXT("/Script/WTIIN.WTCharacterControlData'/Game/WTIIN/CharacterControl/ABC_Top.ABC_Top'"));
	if (TopDataRef.Object)
	{
		CharacterControlManager.Add(ECharacterControlType::Top, TopDataRef.Object);
	}

	static ConstructorHelpers::FObjectFinder<UAnimMontage> ComboActionMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/AM_ComboAttack.AM_ComboAttack'"));
	if (ComboActionMontageRef.Object)
	{
		ComboActionMontage = ComboActionMontageRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UWTComboActionData> ComboActionDataRef(TEXT("/Script/WTIIN.WTComboActionData'/Game/WTIIN/CharacterAction/ABA_ComboAttack.ABA_ComboAttack'"));
	if (ComboActionDataRef.Object)
	{
		ComboActionData = ComboActionDataRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/AM_Dead.AM_Dead'"));
	if (DeadMontageRef.Object)
	{
		DeadMontage = DeadMontageRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UAnimMontage> SkillMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/AM_Skill.AM_Skill'"));
	if (SkillMontageRef.Object)
	{
		SkillActionMontage = SkillMontageRef.Object;
	}

	// Stat Component 
	Stat = CreateDefaultSubobject<UWTCharacterStatComponent>(TEXT("Stat"));

	// Widget Component 
	WidgetContainer = CreateDefaultSubobject<USceneComponent>(TEXT("WidgetContainer"));
	WidgetContainer->SetupAttachment(GetMesh());
	WidgetContainer->SetRelativeLocation(FVector(0.f, 0.f, 180.f)); 
	WidgetContainer->SetAbsolute(false, true, false);

	HpBar = CreateDefaultSubobject<UWTWidgetComponent>(TEXT("HpWidget"));
	HpBar->SetupAttachment(WidgetContainer);
	HpBar->SetRelativeLocation(FVector(40.f, 0.f, 0.f));
	static ConstructorHelpers::FClassFinder<UUserWidget> HpBarWidgetRef(TEXT("/Game/WTIIN/UI/WBP_HpBar.WBP_HpBar_C"));
	if (HpBarWidgetRef.Class)
	{
		HpBar->SetWidgetClass(HpBarWidgetRef.Class);
		HpBar->SetWidgetSpace(EWidgetSpace::Screen);
		HpBar->SetDrawSize(FVector2D(150.0f, 15.0f));
		HpBar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	EnergyBar = CreateDefaultSubobject<UWTWidgetComponent>(TEXT("EnergyWidget"));
	EnergyBar->SetupAttachment(WidgetContainer);
	EnergyBar->SetRelativeLocation(FVector(20.f, 0.f, 0.f));
	static ConstructorHelpers::FClassFinder<UUserWidget> EnergyBarWidgetRef(TEXT("/Game/WTIIN/UI/WBP_EnergyBar.WBP_EnergyBar_C"));
	if (EnergyBarWidgetRef.Class)
	{
		EnergyBar->SetWidgetClass(EnergyBarWidgetRef.Class);
		EnergyBar->SetWidgetSpace(EWidgetSpace::Screen);
		EnergyBar->SetDrawSize(FVector2D(150.0f, 15.0f));
		EnergyBar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}

	// 쿨타임 클라이언트 별 알림.
	Cooldown = CreateDefaultSubobject<UWTWidgetComponent>(TEXT("CooldownWidget"));
	Cooldown->SetupAttachment(WidgetContainer);
	Cooldown->SetRelativeLocation(FVector(20.f, 0.f, 0.f));
	static ConstructorHelpers::FClassFinder<UUserWidget> CooldownWidgetRef(TEXT("/Game/WTIIN/UI/WBP_SkillCooldown.WBP_SkillCooldown_C"));
	if (CooldownWidgetRef.Class)
	{
		Cooldown->SetWidgetClass(CooldownWidgetRef.Class);
		Cooldown->SetWidgetSpace(EWidgetSpace::Screen);
		Cooldown->SetDrawSize(FVector2D(150.0f, 15.0f));
		Cooldown->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Cooldown->SetHiddenInGame(true);
	}

	// Projectile Component
	//static ConstructorHelpers::FClassFinder<AActor> ProjectileBPClass(TEXT("/Game/WTIIN/Blueprint/BP_WTProjectile.BP_WTProjectile_C"));
	//if (ProjectileBPClass.Class != nullptr)
	//{
	//	UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("ProgectileBPClass != nullptr"));
	//	ProjectileClass = ProjectileBPClass.Class;
	//}

	ProjectileClass = AWTProjectileLinear::StaticClass(); // 발사 방식을 직접 선택하도록 

	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Projectile Spawn Point"));
	ProjectileSpawnPoint->SetupAttachment(GetCapsuleComponent());
	ProjectileSpawnPoint->SetRelativeLocation(FVector(0.f, 0.f, 50.f));

	// 현재 디버그용 캐릭터 선택
	SelectedCharacter = FName("Tabi");
	bEnableComboAttack = false;

	// 기본 AnimNotifyTime 값을 설정 (필요에 따라 변경 가능)
	AnimNotifyTime = 0.715267f;
	SkillPlayRate = 1.0f; // 기본 스킬 애니메이션 재생 속도
}

void AWTCharacterBase::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	Stat->OnHpZero.AddUObject(this, &AWTCharacterBase::SetDead);
	Stat->OnStatChanged.AddUObject(this, &AWTCharacterBase::ApplyStat);


	if (!SelectedCharacter.IsNone())
	{
		Stat->SetCharacter(SelectedCharacter);
	}
}

void AWTCharacterBase::SetCharacterControlData(const UWTCharacterControlData* CharacterControlData)
{
	// Pawn
	bUseControllerRotationYaw = CharacterControlData->bUseControllerRotationYaw;

	// CharacterMovement
	GetCharacterMovement()->bOrientRotationToMovement = CharacterControlData->bOrientRotationToMovement;
	GetCharacterMovement()->bUseControllerDesiredRotation = CharacterControlData->bUseControllerDesiredRotation;
	GetCharacterMovement()->RotationRate = CharacterControlData->RotationRate;
}

void AWTCharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTCharacterBase, bCanSkill);
}

void AWTCharacterBase::ApplyStat(const FWTCharacterBaseStat& BaseStat, const FWTCharacterBaseStat& ModifierStat)
{
	float MovementSpeed = (BaseStat + ModifierStat).MovementSpeed;
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
}

//========================================================================================================================
// Melee Attack Section 
//========================================================================================================================

void AWTCharacterBase::ProcessComboCommand()
{
	if (bIsSkillCasting)
	{
		return;
	}

	if (CurrentCombo == 0)
	{
		ComboActionBegin();
		return;
	}

	if (!bEnableComboAttack)
	{
		return;
	}

	if (!ComboTimerHandle.IsValid())
	{
		HasNextComboCommand = false;
	}
	else
	{
		HasNextComboCommand = true;
	}
}

void AWTCharacterBase::ComboActionBegin()
{
	// Combo Status
	CurrentCombo = 1;

	// Movement Setting
	GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);

	// Animation Setting
	const float AttackDelayFrameOffset = 5.f; // 애니메이션 프레임에 맞게 수정되어야 함
	const float AttackSpeedRate = Stat->GetTotalStat().AttackDelay * AttackDelayFrameOffset;
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	AnimInstance->Montage_Play(ComboActionMontage, AttackSpeedRate);

	FOnMontageEnded EndDelegate;
	EndDelegate.BindUObject(this, &AWTCharacterBase::ComboActionEnd);
	AnimInstance->Montage_SetEndDelegate(EndDelegate, ComboActionMontage);

	ComboTimerHandle.Invalidate();
	SetComboCheckTimer();
}

void AWTCharacterBase::ComboActionEnd(UAnimMontage* TargetMontage, bool IsProperlyEnded)
{
	ensure(CurrentCombo != 0);
	CurrentCombo = 0;

	if (!bIsSkillCasting)
	{
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
	}
}

void AWTCharacterBase::SetComboCheckTimer()
{
	int32 ComboIndex = CurrentCombo - 1;
	ensure(ComboActionData->EffectiveFrameCount.IsValidIndex(ComboIndex));

	const float AttackSpeedRate = Stat->GetTotalStat().AttackDelay;
	float ComboEffectiveTime = (ComboActionData->EffectiveFrameCount[ComboIndex] / ComboActionData->FrameRate) / AttackSpeedRate;
	if (ComboEffectiveTime > 0.0f)
	{
		GetWorld()->GetTimerManager().SetTimer(ComboTimerHandle, this, &AWTCharacterBase::ComboCheck, ComboEffectiveTime, false);
	}
}

void AWTCharacterBase::ComboCheck()
{
	ComboTimerHandle.Invalidate();
	if (HasNextComboCommand)
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

		CurrentCombo = FMath::Clamp(CurrentCombo + 1, 1, ComboActionData->MaxComboCount);
		FName NextSection = *FString::Printf(TEXT("%s%d"), *ComboActionData->MontageSectionNamePrefix, CurrentCombo);
		AnimInstance->Montage_JumpToSection(NextSection, ComboActionMontage);
		SetComboCheckTimer();
		HasNextComboCommand = false;
	}
}

void AWTCharacterBase::MeleeAttackHitCheck()
{
	if (!HasAuthority())		// 클라이언트에서 1차적으로 충돌 검사
	{
		FHitResult OutHitResult;
		FCollisionQueryParams Params(SCENE_QUERY_STAT(Attack), false, this);

		//const float AttackDamage = Stat->GetTotalStat().AttackDamage;

		// 가상 함수를 사용해 공격 시작 위치 계산
		const float ExtraForwardOffset = GetMeleeAttackExtraForwardOffset();
		const FVector Start = GetActorLocation() + GetActorForwardVector() * (GetCapsuleComponent()->GetScaledCapsuleRadius() + ExtraForwardOffset);

		// 박스의 중심은 Start에서 전방으로 오프셋(가상 함수로 반환된 값)만큼 이동
		FVector BoxCenter = Start + GetActorForwardVector() * GetMeleeAttackBoxCenterOffset();

		// 가상 함수를 사용해 박스 크기 결정 (기본 1x1m)
		FVector BoxHalfExtent = GetMeleeAttackBoxHalfExtent();
		FQuat Rotation = GetActorRotation().Quaternion();

		bool HitDetected = GetWorld()->SweepSingleByChannel(
			OutHitResult,
			BoxCenter,
			BoxCenter, // 시작과 끝이 동일하여 고정된 박스 검사 수행
			Rotation,
			CCHANNEL_ABACTION,
			FCollisionShape::MakeBox(BoxHalfExtent),
			Params
		);

		float HitCheckTime = GetWorld()->GetGameState()->GetServerWorldTimeSeconds();

		if (HitDetected)
		{	// 클라이언트에서 충돌이 감지되면 서버에 신호 보내기
			ServerRPCAttackHit(OutHitResult, HitCheckTime);
		}

		//if (HitDetected && OutHitResult.GetActor())
		//{
		//	FDamageEvent DamageEvent;
		//	OutHitResult.GetActor()->TakeDamage(AttackDamage, DamageEvent, GetController(), this);
		//}

#if ENABLE_DRAW_DEBUG
		FColor DrawColor = HitDetected ? FColor::Green : FColor::Red;
		DrawDebugBox(GetWorld(), BoxCenter, BoxHalfExtent, Rotation, DrawColor, false, 5.0f);
#endif
	}

}

float AWTCharacterBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	Stat->ApplyDamage(DamageAmount);

	return DamageAmount;
}

//========================================================================================================================
// Ranged Attack Section
//========================================================================================================================

FVector AWTCharacterBase::GetProjectileSpawnLocation() const
{
	float CapsuleRadius = GetCapsuleComponent()->GetScaledCapsuleRadius();
	float ExtraOffset = 30.0f; // 캐릭터 캡슐 내부에서 스폰되면 충돌 문제가 있으므로 추가 오프셋 적용
	FVector SpawnOffset = GetActorForwardVector() * (CapsuleRadius + ExtraOffset);
	return ProjectileSpawnPoint->GetComponentLocation() + SpawnOffset;
}

void AWTCharacterBase::ConfigureProjectile(AWTProjectile* Projectile)
{
	if (!Projectile) return;

	AWTCharacterBase* ProjectileOwner = Cast<AWTCharacterBase>(Projectile->GetOwner());
	Projectile->SetOwner(ProjectileOwner);

	// IWTProjectileInterface를 통해 데미지와 최대 범위를 설정
	if (IWTProjectileInterface* ProjectileInterface = Cast<IWTProjectileInterface>(Projectile))
	{
		ProjectileInterface->SetMaxRange(ProjectileOwner->Stat->GetTotalStat().AttackRange * 100);
		ProjectileInterface->SetDamage(ProjectileOwner->Stat->GetTotalStat().AttackDamage);
	}

	// 발사체의 초기 속도 설정       
	float ProjectileSpeed = 1000.0f;
	Projectile->InitialVelocity = ProjectileOwner->GetActorForwardVector() * ProjectileSpeed;
}

void AWTCharacterBase::ProjectileAttack()
{
	// 공격 간격이 끝나지 않았으면 공격 실행하지 않음
	if (!bCanRangedAttack)
	{
		return;
	}

	// 공격 실행 시 플래그 false로 변경
	bCanRangedAttack = false;

	if (ProjectileClass)
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		// 오프셋이 적용된 발사체 스폰 위치를 가져옴
		FVector SpawnLocation = GetProjectileSpawnLocation();

		AActor* SpawnedProjectile = GetWorld()->SpawnActor<AActor>(
			ProjectileClass,
			SpawnLocation,
			GetActorRotation(),
			SpawnParams
		);

		if (SpawnedProjectile)
		{
			AWTProjectile* MyProjectile = Cast<AWTProjectile>(SpawnedProjectile);
			if (MyProjectile)
			{
				ConfigureProjectile(MyProjectile);
			}
		}
	}

	// 원거리 공격 딜레이를 적용
	float AttackDelay = Stat->GetTotalStat().AttackDelay;
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(RangedAttackCooldownHandle, this, &AWTCharacterBase::ResetRangedAttack, AttackDelay, false);
	}
}

void AWTCharacterBase::ResetRangedAttack()
{
	bCanRangedAttack = true;
	bCanAttack = true;
}


//========================================================================================================================
// Skill Section
//========================================================================================================================

// 스킬 기본 로직
void AWTCharacterBase::Skill()
{
	if (!bCanSkill)
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s %s"), Log_GetLocalRole, Log_GetFuncName, TEXT("bCanSkill is false"));
		return;
	}

	// 에너지 체크 (필요시, 예를 들어 최대 에너지가 요구된다면)
	if (Stat->GetCurrentEnergy() < Stat->GetTotalStat().MaxEnergy)
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s %s"), Log_GetLocalRole, Log_GetFuncName, TEXT("Low Energy"));
		return;
	}

	bCanSkill = false;
	GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);

	if (HasAuthority())
	{
		// 스킬 캐스팅 중이거나 쿨타임 중이면 실행 불가
		if (bIsSkillCasting || bIsSkillOnCooldown)
		{
			UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("SkillCasting Or SkillCooldown"));
			return;
		}

		// 에너지 소모
		float Consumed = ConsumeSkillEnergy(Stat->GetTotalStat().MaxEnergy);

		UE_LOG(LogWTNetwork, Log, TEXT("%s - complete Consume Energy"), Log_GetFuncName);

		// 스킬 캐스팅 상태로 전환 및 이동 정지
		bIsSkillCasting = true;
		
		FTimerHandle SkillAnimTimerHandle;
		GetWorldTimerManager().SetTimer(SkillAnimTimerHandle, FTimerDelegate::CreateLambda([&] {

			// SkillActionEnd 함수의 내용. 서버 최적화를 위해 몽타주 델리게이트에서 분리시킴.
			bIsSkillCasting = false;
			GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);

			StartSkillCooldown();
			}), SkillTime, false);

		// 애니메이션 동기화
		for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
		{
			if (PlayerController && GetController() != PlayerController)	// 스킬 시전한 플레이어 제외. 
			{
				AWTCharacterBase* OtherPlayer = Cast<AWTCharacterBase>(PlayerController->GetPawn());
				if (OtherPlayer)
				{
					OtherPlayer->ClientRPCPlaySkillAnimation(this);
				}
			}
		}

		// 애님 노티파이 서버에서 수행되지 않는 사유로 인해 타이머로 호출.
		FTimerHandle AnimNotifyHandle;
		GetWorldTimerManager().SetTimer(AnimNotifyHandle, FTimerDelegate::CreateLambda([&] {
			SkillHitCheck();
			}), AnimNotifyTime, false);

	}
	else
	{	// 클라이언트에서. 스킬 시전한 플레이어는 로컬에서 바로 재생함.
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance && SkillActionMontage)
		{
			AnimInstance->StopAllMontages(0.0f);
			AnimInstance->Montage_Play(SkillActionMontage, SkillPlayRate);
		}

		// 서버 네트워크 대역폭 최적화로 인해 실행한 클라에서는 직접 타이머로 호출.
		FTimerHandle AnimNotifyHandle;
		GetWorldTimerManager().SetTimer(AnimNotifyHandle, FTimerDelegate::CreateLambda([&] {
			ExecuteSkill();
			}), AnimNotifyTime, false);

		FTimerHandle SkillAnimTimerHandle;
		GetWorldTimerManager().SetTimer(SkillAnimTimerHandle, FTimerDelegate::CreateLambda([&] {
			GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
			}), SkillTime, false);	
		// Movement mode 되돌리는 타이머
	}
}

// 스킬 애니메이션 재생 함수 
void AWTCharacterBase::PlaySkillAnimation()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && SkillActionMontage)
	{
		AnimInstance->Montage_Play(SkillActionMontage, 1.0f);
		FOnMontageEnded EndDelegate;
		EndDelegate.BindUObject(this, &AWTCharacterBase::SkillActionEnd);
		AnimInstance->Montage_SetEndDelegate(EndDelegate, SkillActionMontage);
	}
}

void AWTCharacterBase::SkillHitCheck()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s %s"), Log_GetFuncName, Log_GetLocalRole);
	// 스킬 캐스팅 중일 때(= 적절히 스킬이 수행되었을 때)
	if (bIsSkillCasting)
	{
		// 스킬 효과를 실행
		ExecuteSkill();
	}
}

void AWTCharacterBase::ExecuteSkill()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s %s"), Log_GetFuncName, *GetName());
	// 실제 구현할 스킬 효과를 담는 함수
	

	if (GetWorld())
	{
		UMaterialInstance* BaseMaterial = LoadObject<UMaterialInstance>(
			nullptr, TEXT("/Game/WTIIN/MaterialLibrary/MI_SkillArea.MI_SkillArea")
		);

		if (!BaseMaterial)
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to load material instance at runtime! Check asset path."));
			return;
		}

		float DesiredRadius = GetSkillAreaRadius();
		float DesiredLifeTime = GetSkillAreaLifeTime();
		FName DesiredEffect = GetSkillAreaEffectType();  

		FVector SpawnLocation = GetActorLocation();
		FRotator SpawnRotation = GetActorRotation();
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;

		AWTSkillArea* SkillAreaActor = GetWorld()->SpawnActor<AWTSkillArea>(
			AWTSkillArea::StaticClass(), SpawnLocation, SpawnRotation, SpawnParams
		);

		if (SkillAreaActor)
		{
			SkillAreaActor->InitializeSkillArea(this, BaseMaterial, DesiredRadius, DesiredLifeTime, DesiredEffect);
		}
	}
}

void AWTCharacterBase::SkillActionEnd(UAnimMontage* Montage, bool bInterrupted)
{
	// 스킬 애니메이션이 끝났으면
	bIsSkillCasting = false;
	GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);

	// 스킬 쿨타임 적용 (기본 스탯의 값 사용)
	StartSkillCooldown();
}

void AWTCharacterBase::ApplySkillCooldown(float CooldownTime) 
{
	// 스킬 쿨타임 중으로 전환
	bIsSkillOnCooldown = true;

	if (GetWorld()) 
	{
		// 쿨타임 타이머 시작
		GetWorld()->GetTimerManager().SetTimer(SkillCooldownHandle, this, &AWTCharacterBase::OnSkillCooldownComplete, CooldownTime, false);
		UE_LOG(LogTemp, Log, TEXT("Skill cooldown started for %s: %f seconds"), *GetName(), CooldownTime);
		//OnSkillCooldownStarted.Broadcast(CooldownTime);
		//SkillCooldownTotal = CooldownTime;
		//SkillCooldownStartTime = GetWorld()->GetTimeSeconds();
		//GetWorld()->GetTimerManager().SetTimer(SkillCooldownUpdateTimerHandle, this, &AWTCharacterBase::UpdateSkillCooldownWidget, 0.1f, true);
	}

	ClientRPCCooldown(CooldownTime);
}

void AWTCharacterBase::StartSkillCooldown() // 스킬 쿨타임 시작하는 함수
{
	float DefaultCooldown = Stat->GetTotalStat().SkillCooldown;
	ApplySkillCooldown(DefaultCooldown);
}

void AWTCharacterBase::OnSkillCooldownComplete()	// 스킬 쿨타임 끝나면 호출되는 함수.
{
	// 스킬 쿨타임이 끝났으면
	bIsSkillOnCooldown = false; 
	bCanSkill = true;
	UE_LOG(LogTemp, Log, TEXT("Skill cooldown completed for %s"), *GetName());
	OnSkillCooldownFinished.Broadcast(); // 쿨타임이 끝남을 알림


}

float AWTCharacterBase::ConsumeSkillEnergy(float EnergyCost) 
{
	return Stat->ConsumeEnergy(EnergyCost);
}

//========================================================================================================================
// Default Attack Section	/	기본 공격 섹션
//========================================================================================================================
void AWTCharacterBase::Attack()
{
	bCanAttack = false;
	// Movement Setting

	const float AttackDelayFrameOffset = 5.f; // 애니메이션 프레임에 맞게 수정되어야 함
	const float AttackSpeedRate = Stat->GetTotalStat().AttackDelay * AttackDelayFrameOffset;
	if (Stat->GetTotalStat().AttackTypeFlag > 0.5)
	{
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);

		float AttackTime = 1.466667f;
		float AttackEndTime = AttackTime / AttackSpeedRate;

		FTimerHandle ActionAnimTimerHandle;
		GetWorldTimerManager().SetTimer(ActionAnimTimerHandle, FTimerDelegate::CreateLambda([&] {
			bCanAttack = true;
			GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
			}), AttackEndTime, false);
	}
	else
	{
		ProjectileAttack();
	}


	if (HasAuthority())
	{
		// 애니메이션 동기화 및 액터 실행 지시
		for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
		{
			if (PlayerController && GetController() != PlayerController)	// 스킬 시전한 플레이어 제외. 
			{
				AWTCharacterBase* OtherPlayer = Cast<AWTCharacterBase>(PlayerController->GetPawn());
				if (OtherPlayer)
				{
					OtherPlayer->ClientRPCPlayAttackAnimation(this);
				}
			}
		}
	}
	else
	{
		// Animation Setting
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		AnimInstance->Montage_Play(ComboActionMontage, AttackSpeedRate);
	}

}

void AWTCharacterBase::AttackHitConfirm(AActor* HitActor)
{
	const float AttackDamage = Stat->GetTotalStat().AttackDamage;
	FDamageEvent DamageEvent;
	HitActor->TakeDamage(AttackDamage, DamageEvent, GetController(), this);
}

//========================================================================================================================
// Dead Section
//========================================================================================================================
void AWTCharacterBase::SetDead()
{
	if (HasAuthority())
	{
		SetActorEnableCollision(false);
		//if (HpBar)
		//{
		//	HpBar->SetHiddenInGame(true);
		//}
		//if (EnergyBar)
		//{
		//	EnergyBar->SetHiddenInGame(true);
		//}

		for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
		{
			AWTCharacterBase* OtherPlayer = Cast<AWTCharacterBase>(PlayerController->GetPawn());
			if (OtherPlayer)
			{
				OtherPlayer->ClientRPCDead(this);
			}
		}
	}	
}

void AWTCharacterBase::PlayDeadAnimation()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	AnimInstance->StopAllMontages(0.0f);
	AnimInstance->Montage_Play(DeadMontage, 1.0f);
}

//========================================================================================================================
// Widget Section
//========================================================================================================================
 
void AWTCharacterBase::SetupCharacterWidget(UWTUserWidget* InUserWidget)
{
	UWTHpBarWidget* HpBarWidget = Cast<UWTHpBarWidget>(InUserWidget);
	if (HpBarWidget)
	{
		HpBarWidget->SetMaxHp(Stat->GetTotalStat().MaxHp);
		HpBarWidget->UpdateHpBar(Stat->GetCurrentHp());
		Stat->OnHpChanged.AddUObject(HpBarWidget, &UWTHpBarWidget::UpdateHpBar);
	}

	UWTEnergyBarWidget* EnergyBarWidget = Cast<UWTEnergyBarWidget>(InUserWidget);
	if (EnergyBarWidget)
	{
		EnergyBarWidget->SetMaxEnergy(Stat->GetTotalStat().MaxEnergy);
		EnergyBarWidget->UpdateEnergyBar(Stat->GetCurrentEnergy());
		Stat->OnEnergyChanged.AddUObject(EnergyBarWidget, &UWTEnergyBarWidget::UpdateEnergyBar);
	}

	UWTSkillCooldownWidget* SkillCooldownWidget = Cast<UWTSkillCooldownWidget>(InUserWidget);
	if (SkillCooldownWidget)
	{
		OnSkillCooldownStarted.AddUObject(SkillCooldownWidget, &UWTSkillCooldownWidget::OnSkillCooldownStartedHandler);
		OnSkillCooldownUpdated.AddUObject(SkillCooldownWidget, &UWTSkillCooldownWidget::OnSkillCooldownUpdatedHandler);
		OnSkillCooldownFinished.AddUObject(SkillCooldownWidget, &UWTSkillCooldownWidget::OnSkillCooldownFinishedHandler);
	}
}


void AWTCharacterBase::UpdateSkillCooldownWidget()
{
	float Elapsed = GetWorld()->GetTimeSeconds() - SkillCooldownStartTime;
	float Remaining = FMath::Max(SkillCooldownTotal - Elapsed, 0.f);

	OnSkillCooldownUpdated.Broadcast(Remaining);

	if (Remaining <= 0.f)
	{
		GetWorld()->GetTimerManager().ClearTimer(SkillCooldownUpdateTimerHandle);
	}
}

//========================================================================================================================
// Replecation Section / 리플리케이션 섹션
//========================================================================================================================

void AWTCharacterBase::ClientRPCPlaySkillAnimation_Implementation(AWTCharacterBase* CharacterToPlay)
{
	UAnimInstance* AnimInstance = CharacterToPlay->GetMesh()->GetAnimInstance();
	if (AnimInstance && SkillActionMontage)
	{
		AnimInstance->StopAllMontages(0.0f);
		AnimInstance->Montage_Play(SkillActionMontage, SkillPlayRate);
	}

	//CharacterToPlay->ExecuteSkill();

	FTimerHandle AnimNotifyHandle;
	GetWorldTimerManager().SetTimer(AnimNotifyHandle, FTimerDelegate::CreateLambda([=] {
		CharacterToPlay->ExecuteSkill();
		}), AnimNotifyTime, false);
}


void AWTCharacterBase::ClientRPCPlayAttackAnimation_Implementation(AWTCharacterBase* CharacterToPlay)
{
	// Animation Setting
	const float AttackDelayFrameOffset = 5.f; // 애니메이션 프레임에 맞게 수정되어야 함
	const float AttackSpeedRate = Stat->GetTotalStat().AttackDelay * AttackDelayFrameOffset;
	UAnimInstance* AnimInstance = CharacterToPlay->GetMesh()->GetAnimInstance();
	if (AnimInstance && ComboActionMontage)
	{
		AnimInstance->StopAllMontages(0.0f);
		AnimInstance->Montage_Play(ComboActionMontage, AttackSpeedRate);
	}

	if (Stat->GetTotalStat().AttackTypeFlag > 0.5)
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("Attack"));
	}
	else
	{	// Projectile Attack 
		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("Projectile Attack"));
		if (CharacterToPlay->ProjectileClass)
		{
			UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = CharacterToPlay;
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			// 오프셋이 적용된 발사체 스폰 위치를 가져옴
			FVector SpawnLocation = CharacterToPlay->GetProjectileSpawnLocation();

			AActor* SpawnedProjectile = GetWorld()->SpawnActor<AActor>(
				CharacterToPlay->ProjectileClass,
				SpawnLocation,
				CharacterToPlay->GetActorRotation(),
				SpawnParams
			);

			if (SpawnedProjectile)
			{
				AWTProjectile* MyProjectile = Cast<AWTProjectile>(SpawnedProjectile);
				if (MyProjectile)
				{
					ConfigureProjectile(MyProjectile);
				}
			}
		}
	}
}

void AWTCharacterBase::ClientRPCDead_Implementation(AWTCharacterBase* DeadCharacter)
{
	DeadCharacter->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);
	DeadCharacter->PlayDeadAnimation();
	DeadCharacter->SetActorEnableCollision(false);
	if (DeadCharacter->HpBar)
	{
		DeadCharacter->HpBar->SetHiddenInGame(true);
	}
	if (DeadCharacter->EnergyBar)
	{
		DeadCharacter->EnergyBar->SetHiddenInGame(true);
	}
}

void AWTCharacterBase::ClientRPCCooldown_Implementation(float CooldownTime)
{
	if (GetWorld())
	{
		Cooldown->SetHiddenInGame(false);
		// 쿨타임 타이머 시작
		//GetWorld()->GetTimerManager().SetTimer(SkillCooldownHandle, this, &AWTCharacterBase::OnSkillCooldownComplete, CooldownTime, false);
		UE_LOG(LogTemp, Log, TEXT("Skill cooldown started for %s: %f seconds"), *GetName(), CooldownTime);
		OnSkillCooldownStarted.Broadcast(CooldownTime);
		SkillCooldownTotal = CooldownTime;
		SkillCooldownStartTime = GetWorld()->GetTimeSeconds();
		GetWorld()->GetTimerManager().SetTimer(SkillCooldownUpdateTimerHandle, this, &AWTCharacterBase::UpdateSkillCooldownWidget, 0.1f, true);

		FTimerHandle Handle;
		GetWorldTimerManager().SetTimer(Handle, FTimerDelegate::CreateLambda([&] {
			Cooldown->SetHiddenInGame(true);
			}), CooldownTime, false);
	}
}



void AWTCharacterBase::ServerRPCAttackHit_Implementation(const FHitResult& HitResult, float HitCheckTime)
{
	float AcceptCheckDistance = 300.0f;

	AActor* HitActor = HitResult.GetActor();
	if (::IsValid(HitActor))
	{
		const FVector HitLocation = HitResult.Location;
		const FBox HitBox = HitActor->GetComponentsBoundingBox();
		const FVector ActorBoxCenter = (HitBox.Min + HitBox.Max) * 0.5f;
		if (FVector::DistSquared(HitLocation, ActorBoxCenter) <= AcceptCheckDistance * AcceptCheckDistance)
		{
			// 최종 확인 후 데미지를 전달하는 함수
			AttackHitConfirm(HitActor);
		}
		else
		{
			UE_LOG(LogWTNetwork, Warning, TEXT("%s"), TEXT("HitTest Rejected!"));
		}
	}
}

void AWTCharacterBase::ServerRPCAttackMiss_Implementation()
{
	
}

void AWTCharacterBase::ClientRPCAfterProjectileAttack_Implementation(AWTCharacterBase* CharacterToPlay)
{
	if (CharacterToPlay->ProjectileClass)
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = CharacterToPlay;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		// 오프셋이 적용된 발사체 스폰 위치를 가져옴
		FVector SpawnLocation = CharacterToPlay->GetProjectileSpawnLocation();

		AActor* SpawnedProjectile = GetWorld()->SpawnActor<AActor>(
			CharacterToPlay->ProjectileClass,
			SpawnLocation,
			CharacterToPlay->GetActorRotation(),
			SpawnParams
		);

		if (SpawnedProjectile)
		{
			AWTProjectile* MyProjectile = Cast<AWTProjectile>(SpawnedProjectile);
			if (MyProjectile)
			{
				ConfigureProjectile(MyProjectile);
			}
		}
	}
}

//========================================================================================================================
// Skill Replication Section / 스킬 리플리케이션 섹션
//========================================================================================================================
void AWTCharacterBase::OnRep_CanSkill()
{
	UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, *GetName());
}
