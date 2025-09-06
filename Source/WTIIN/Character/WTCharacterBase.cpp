// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterBase.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "WTCharacterControlData.h"
#include "ActorProjectile/WTProjectileLinear.h"
#include "ActorSkill/WTSkillArea.h"
#include "Animation/AnimMontage.h"
#include "WTComboActionData.h"
#include "Physics/WTCollision.h"
#include "Engine/DamageEvents.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "CharacterStat/WTRewindComponent.h"
#include "UI/WTWidgetComponent.h"
#include "UI/WTHpBarWidget.h"
#include "UI/WTEnergyBarWidget.h"
#include "Interface/WTProjectileInterface.h"
#include "Actor/WTForcePortal.h"
#include "Actor/WTPlayerGrave.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "GameFramework/GameStateBase.h"
#include "Game/WTGameState.h"
#include "Actor/WTBush.h"
#include "GameFramework/PlayerInput.h"
#include "Actor/WTBreakableBlockActor.h"

#include "Actor/WTBushCluster.h"

#include "EngineUtils.h"	// Ranged - for 사용
#include "WTIIN.h"			// 로그

// 리플리케이션 등록 매크로
#include "Net/UnrealNetwork.h"

// 쿨타임위젯
#include "UI/WTSkillCooldownWidget.h"

// PlayerState 위치 지정위함
#include "Interface/WTGameInterface.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/PlayerState.h"
#include "Interface/WTPlayerStateInterface.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "Game/WTGameMode.h"
#include "Character/WTCharacterPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "Game/WTPlayerState.h"	

// 이펙트 재생 위함
#include "CharacterPlayable/WTCharacterMad.h"
#include "CharacterPlayable/WTCharacterTabi.h"
#include "CharacterPlayable/WTCharacterSley.h"

// 임시
#include "Player/WTPlayerController.h"

// Sets default values
AWTCharacterBase::AWTCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	// Pawn
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);	
	GetCapsuleComponent()->SetCollisionProfileName(CPROFILE_WTREDCAPSULE);			// 임시로 Red팀 캡슐 콜리전으로 지정.
		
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
	GetMesh()->SetRenderCustomDepth(true);

	// 스켈레탈 매쉬
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshRef(TEXT("/Script/Engine.SkeletalMesh'/Game/WTIIN/Model/Tabi/SM_Tabi.SM_Tabi'"));
	if (CharacterMeshRef.Object)
	{
		GetMesh()->SetSkeletalMesh(CharacterMeshRef.Object);
	}

	// 애니메이션 블루프린트
	static ConstructorHelpers::FClassFinder<UAnimInstance> AnimInstanceClassRef(TEXT("/Game/WTIIN/Animation/Tabi/ABP_Tabi.ABP_Tabi_C"));
	if (AnimInstanceClassRef.Class)
	{
		GetMesh()->SetAnimInstanceClass(AnimInstanceClassRef.Class);
	}

	// 데이터 에셋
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

	// 애님 몽타주
	static ConstructorHelpers::FObjectFinder<UAnimMontage> AttackMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Tabi/AM_TabiAttack.AM_TabiAttack'"));
	if (AttackMontageRef.Object)
	{
		AttackMontage = AttackMontageRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UAnimMontage> DeadMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Tabi/AM_TabiDead.AM_TabiDead'"));
	if (DeadMontageRef.Object)
	{
		DeadMontage = DeadMontageRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UAnimMontage> SkillMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Tabi/AM_TabiSkill.AM_TabiSkill'"));
	if (SkillMontageRef.Object)
	{
		SkillActionMontage = SkillMontageRef.Object;
		SkillTime = SkillActionMontage->GetPlayLength();
	}

	static ConstructorHelpers::FObjectFinder<UAnimMontage> RewindMontageRef(TEXT("/Script/Engine.AnimMontage'/Game/WTIIN/Animation/Rico/AM_RicoRewind.AM_RicoRewind'"));
	if (RewindMontageRef.Object)
	{
		RewindMontage = RewindMontageRef.Object;
	}

	// Stat Component 
	Stat = CreateDefaultSubobject<UWTCharacterStatComponent>(TEXT("Stat"));

	// Widget BP Reference 
	static ConstructorHelpers::FClassFinder<UOverlayBarWidget> OverlayBP(TEXT("/Game/WTIIN/UI/WBP_OverlayBar.WBP_OverlayBar_C"));
	if (OverlayBP.Succeeded())
	{
		OverlayBarClass = OverlayBP.Class;
	}

	// 쿨타임 위젯 레퍼런스 초기화
	SkillCooldownWidgetInstance = nullptr;

	// InvincibilitySphere Component
	InvincibilitySphere = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("InvincibilitySphere"));
	InvincibilitySphere->SetupAttachment(RootComponent);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		InvincibilitySphere->SetStaticMesh(SphereMesh.Object);
		InvincibilitySphere->SetRelativeScale3D(FVector(2.5f));
	}
	InvincibilitySphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	InvincibilitySphere->SetHiddenInGame(true);

	// 패키징 시 머터리얼 인스턴스 누락되지 않기 위함.
	static ConstructorHelpers::FObjectFinder<UMaterialInstance> InvincibleMaterial(TEXT("/Game/WTIIN/MaterialLibrary/MI_Invincible"));

	// Projectile Component
	ProjectileClass = AWTProjectileLinear::StaticClass(); // 발사 방식을 직접 선택하도록 

	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Projectile Spawn Point"));
	ProjectileSpawnPoint->SetupAttachment(GetCapsuleComponent());
	ProjectileSpawnPoint->SetRelativeLocation(FVector(0.f, 0.f, 30.f));

	RewindComponent = CreateDefaultSubobject<UWTRewindComponent>(TEXT("RewindComponent"));

	// 플레이어 개별 인디케이터 부착
	FootIndicator = CreateDefaultSubobject<UFootIndicatorComponent>(TEXT("FootIndicator"));
	FootIndicator->SetupAttachment(GetRootComponent());
	LookIndicator = CreateDefaultSubobject<ULookDirectionIndicatorComponent>(TEXT("LookIndicator"));
	LookIndicator->SetupAttachment(GetRootComponent());

	// 현재 디버그용 캐릭터 선택
	SelectedCharacter = FName("Tabi");

	// 기본 AnimNotifyTime 값을 설정 (필요에 따라 변경 가능)
	SkillAnimNotifyTime = 0.715267f; // Tabi
	SkillPlayRate = 1.0f; // 기본 스킬 애니메이션 재생 속도

	bCanAttack = true;
	bCanSkill = true;
	bIsKnockback = false;

	Stat->OnHpLost.AddUObject(this, &AWTCharacterBase::FlashCharRed);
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

#if WITH_EDITOR
	if (InvincibilitySphere)
	{
		InvincibilitySphere->SetIsTemporarilyHiddenInEditor(true);
	}
#endif
}

void AWTCharacterBase::BeginPlay()
{
	Super::BeginPlay();

	if (!(IsNetMode(NM_DedicatedServer)) && OverlayBarClass)
	{
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
		// GetController() 대신 항상 로컬 PC를 가져옴
		APlayerController* LocalPC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (LocalPC)
		{
			OverlayBar = CreateWidget<UOverlayBarWidget>(LocalPC, OverlayBarClass);
			OverlayBar->AddToViewport(0);

			SetupCharacterWidget(OverlayBar->HpBar);
			SetupCharacterWidget(OverlayBar->EnergyBar);
		}

		// 2) 처음에는 무조건 숨김 상태로 세팅
		if (OverlayBar)
		{
			OverlayBar->SetVisibility(ESlateVisibility::Hidden);
			bOverlayShown = false;
		}

		if (IsNetMode(NM_ListenServer) || IsNetMode(NM_Standalone))
		{
			// 3) 가시성 설정
			OverlayBar->SetVisibility(ESlateVisibility::Visible);
			OverlayBar->SetNicknameVisibility(ESlateVisibility::Hidden);
			bOverlayShown = true;
		}
		else if (IsNetMode(NM_Client))
		{
			// 3) GameState의 SelectCharacterRemainingTime 값을 읽어서
			AWTGameState* GS = GetWorld()->GetGameState<AWTGameState>();
			if (GS && GS->SelectCharacterRemainingTime <= 0.0f)
			{
				// 이미 시간이 0 이하라면 즉시 Visible로 바꾼다
				OverlayBar->SetVisibility(ESlateVisibility::Visible);
				bOverlayShown = true;
			}

			AWTPlayerState* WTPS = GetPlayerState<AWTPlayerState>();
			if (WTPS)
			{
				OverlayBar->SetNickname(WTPS->GetPlayerName());
			}
		}

		CharColorMat = GetMesh()->CreateDynamicMaterialInstance(0);
		CharColorMat->SetVectorParameterValue(TEXT("CharColor"), FLinearColor::Black);

		UpdateIndicatorColors();
		InitializeOpacityMaterial();

		AttackIndicatorSpec.Depth = Stat->GetBaseStat().AttackRange * 100.f;
	}
}

void AWTCharacterBase::Tick(float DeltaTime)
{
	if (!OverlayBar) return;

	// SelectCharacterRemainingTime이 0이 된 순간에만 한 번 켜도록 체크
	if (!bOverlayShown)
	{
		AWTGameState* GS = GetWorld()->GetGameState<AWTGameState>();
		if (GS && GS->SelectCharacterRemainingTime <= 0.0f)
		{
			OverlayBar->SetVisibility(ESlateVisibility::Visible);
			bOverlayShown = true;
		}
	}

	 // 1) 캐릭터 월드 위치
	FVector CharWorld = GetActorLocation();

	// 2) 로컬 플레이어 컨트롤러 가져오기
	APlayerController* LocalPC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!LocalPC) return;

	// 3) 월드→스크린
	FVector2D ScreenPos;
	if (!LocalPC->ProjectWorldLocationToScreen(CharWorld, ScreenPos))
		return;

	// 4) 오프셋 계산
	ScreenPos.X -= OverlayBar->GetDesiredSize().X * 0.25f;
	ScreenPos.Y -= OverlayBar->GetDesiredSize().Y + 25.f;

	// 5) 뷰포트에 위치 적용
	OverlayBar->SetPositionInViewport(ScreenPos, /*bRemoveDPIScale=*/ true);
}

void AWTCharacterBase::PossessedBy(AController* NewController)
{	// 서버에서만 호출. 콜리전 프리셋 설정하기 위함
	Super::PossessedBy(NewController);
	IWTPlayerControllerInterface* WTPC = Cast<IWTPlayerControllerInterface>(NewController);
	if (WTPC)
	{
		SetTeamCollisionPreset();	
	}
}

// 클라이언트에서 처음 호출되는, PlayerState 관련 로직
void AWTCharacterBase::OnRep_PlayerState()
{	
	Super::OnRep_PlayerState();

	SetTeamCollisionPreset();

	// TopBar 이미지 설정하기 위함.
	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		IWTPlayerControllerInterface* WTController = Cast<IWTPlayerControllerInterface>(PlayerController);
		if (WTController)
		{
			WTController->SetTopBarImage();
		}
	}

	// 인디케이터 업데이트
	FTimerHandle TimerHandle;
	GetWorldTimerManager().SetTimer(TimerHandle, [this]()
		{
			UpdateIndicatorColors();
		}, 0.1f, false);

	// 카메라 업데이트(초기 Invert 설정)
	if (IsLocallyControlled())
	{
		if (AWTCharacterPlayer* PlayerChar = Cast<AWTCharacterPlayer>(this))
		{
			const bool bInvert = PlayerChar->GetTeam() == 0;
			PlayerChar->SetInvertInput(bInvert);
		}
	}
}

void AWTCharacterBase::Destroyed()
{
	Super::Destroyed();

	if (!(IsNetMode(NM_DedicatedServer)) && OverlayBarClass)
	{
		// GetController() 대신 항상 로컬 PC를 가져옴
		APlayerController* LocalPC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (LocalPC)
		{
			if (OverlayBar)
			{
				OverlayBar->RemoveFromParent();
			}
		}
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

void AWTCharacterBase::SetTeamCollisionPreset()
{
	UE_LOG(LogTemp, Log, TEXT("SetTeamCollisionPreset"));
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState());
	if (WTPlayerState)
	{
		UCapsuleComponent* Capsule = GetCapsuleComponent();
		if (WTPlayerState->GetTeam() == 0)
		{
			GetCapsuleComponent()->SetCollisionProfileName(CPROFILE_WTREDCAPSULE);
			UE_LOG(LogTemp, Log, TEXT("RedCapsule - SetTeamCollisionPreset / NetMode : %d"), GetNetMode());
		}
		else if (WTPlayerState->GetTeam() == 1)
		{
			GetCapsuleComponent()->SetCollisionProfileName(CPROFILE_WTBLUECAPSULE);
			UE_LOG(LogTemp, Log, TEXT("BlueCapsule - SetTeamCollisionPreset / NetRole : %d"), GetNetMode());
		}
	}
}

void AWTCharacterBase::ApplyStat(const FWTCharacterBaseStat& BaseStat, const FWTCharacterBaseStat& ModifierStat)
{
	float MovementSpeed = (BaseStat + ModifierStat).MovementSpeed;
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
}

uint8 AWTCharacterBase::GetTeam()
{
	AWTPlayerState* WTPS = GetPlayerState<AWTPlayerState>();
	if (WTPS)
	{
		//UE_LOG(LogTemp, Log, TEXT("GetTeam Not null"));
		return WTPS->GetTeam();
	}
	//UE_LOG(LogTemp, Log, TEXT("GetTeam null"));
	return 0;	// 디버깅 용으로 일단 false 를 return 하도록 함.
	// NonPlayer 는 PlayerState 존재하지 않음.
}

uint8 AWTCharacterBase::GetLocalPlayerTeam() const
{
	// 내 로컬 컨트롤러 = GetWorld()->GetFirstPlayerController()
	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PC && PC->IsLocalController())
	{
		if (IWTPlayerStateInterface* PS = Cast<IWTPlayerStateInterface>(PC->PlayerState))
		{
			return PS->GetTeam();
		}
	}

	// 준비되지 않았으면 알 수 없는 값(255)을 반환
	return 255;
}

void AWTCharacterBase::SetOutlineEnabled(bool bEnable)
{
	if (USkeletalMeshComponent* CharMesh = GetMesh())
	{
		CharMesh->SetRenderCustomDepth(bEnable);
		CharMesh->MarkRenderStateDirty();

		CharMesh->SetCustomDepthStencilWriteMask(ERendererStencilMask::ERSM_Default); // "Full"에 해당
		CharMesh->SetCustomDepthStencilValue(bEnable ? 1 : 0);
	}
	UE_LOG(LogTemp, Log, TEXT("Call SetOutlineEnabled"));
}

//========================================================================================================================
// Default Attack Section / 공통 공격 로직 
//========================================================================================================================

void AWTCharacterBase::Attack()
{
	// 공격 대기 중이면 무시 (중복 공격 방지)
	if (!bCanAttack) return;

	// 무적 상태일 때 공격 입력 무시
	if (bIsInvincible)
	{
		return;
	}
	
	// 스킬 시전 중이면 공격 입력 무시
	if (bIsSkillCasting)
	{
		return;
	}

	bCanAttack = false;

	// 공격 시작 시, 로컬의 공격 버튼 비활성화
	if (IsLocallyControlled())
	{
		if (auto* WTPC = Cast<IWTPlayerControllerInterface>(GetController()))
		{
			WTPC->SetAttackWidgetInput(false);
		}
	}

	// 움직임 중단
	GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);

	float AttackDelay = this->Stat->GetTotalStat().AttackDelay;
	float MontageLength = AttackMontage->GetPlayLength(); 

	// 동적으로 AttackDelayFrameOffset을 계산합니다.
	// 식: AttackDelayFrameOffset = MontageLength / (AttackDelay * AttackDelay)
	float CalculatedAttackDelayFrameOffset = MontageLength / (AttackDelay * AttackDelay);

	float AttackSpeedRate = AttackDelay * CalculatedAttackDelayFrameOffset;
	float AttackEndTime = MontageLength / AttackSpeedRate;

	GetWorldTimerManager().SetTimer(
		ActionAnimTimerHandle,
		FTimerDelegate::CreateWeakLambda(this, [this] 
		{
			bCanAttack = true;

			// 공격 종료시, 로컬의 공격 버튼 재활성화
			if (IsLocallyControlled())
			{
				if (auto* WTPC = Cast<IWTPlayerControllerInterface>(GetController()))
				{
					if (!bForceAttackUIDisabled)
					{
						WTPC->SetAttackWidgetInput(true);
					}
				}
			}

			UCharacterMovementComponent* CharMove = GetCharacterMovement();
			if (!CharMove) return;

			if (bIsSkillCasting) {
				// 스킬이 이동을 홀드 중 → 이동 복구를 미뤄둔다
				bPendingRestoreMovement = true;
			}
			else {
				// 스킬 아님 → 즉시 걷기로 복구
				CharMove->SetMovementMode(MOVE_Walking);
			}
		}),
		AttackEndTime, false
	);
	
	if (GetNetMode() == ENetMode::NM_DedicatedServer)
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
		AnimInstance->Montage_Play(AttackMontage, AttackSpeedRate);
		PlayAttackSound();
	}
}

void AWTCharacterBase::AttackHitConfirm(AActor* HitActor, FHitResult const& HitResult)
{	
	if (!HitActor) return;

	AWTCharacterBase* Victim = Cast<AWTCharacterBase>(HitActor);
	if (Victim)
	{	// 맞은 대상이 캐릭터가 아닐 수 있음.
		if (Victim->bIsInvincible) { return; }
	}
	
	
	const float AttackDamage = Stat->GetTotalStat().AttackDamage;
	UE_LOG(LogTemp, Log, TEXT("AttackDamage: %f"), AttackDamage);

	FVector AttackDir = (HitActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s - HitLocation : %f, %f"), Log_GetFuncName, HitResult.ImpactPoint.X, HitResult.ImpactPoint.Y);
	UGameplayStatics::ApplyPointDamage(HitActor, AttackDamage, AttackDir, HitResult, GetController(), this, UDamageType::StaticClass());

	if (HasAuthority())
	{
		const float HitEnergy = Stat->GetTotalStat().HitEnergy;
		Stat->SetEnergy(Stat->GetCurrentEnergy() + HitEnergy);
	}
}

void AWTCharacterBase::AttackHitCheck()
{
	if (Stat->GetTotalStat().AttackTypeFlag < 0.5)
	{
		// 디폴트 근접 공격 로직 (타비)
		if (!IsNetMode(NM_DedicatedServer)) // 클라이언트에서 1차적으로 충돌 검사
		{
			UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
			TArray<FHitResult> HitResults;
			FCollisionQueryParams Params(SCENE_QUERY_STAT(Attack), false, this);

			// 가상 함수를 사용해 공격 시작 위치 계산
			const float ExtraForwardOffset = GetMeleeAttackExtraForwardOffset();
			const FVector Start = GetActorLocation() + GetActorForwardVector() * (GetCapsuleComponent()->GetScaledCapsuleRadius() + ExtraForwardOffset);

			// 박스의 중심은 Start에서 전방으로 오프셋(가상 함수로 반환된 값)만큼 이동
			FVector BoxCenter = Start + GetActorForwardVector() * GetMeleeAttackBoxCenterOffset();

			// 가상 함수를 사용해 박스 크기 결정 (기본 1x1m)
			FVector BoxHalfExtent = GetMeleeAttackBoxHalfExtent();
			FQuat Rotation = GetActorRotation().Quaternion();

			bool HitDetected = GetWorld()->SweepMultiByChannel(
				HitResults,
				BoxCenter,
				BoxCenter, // 시작과 끝이 동일하여 고정된 박스 검사 수행
				Rotation,
				CCHANNEL_WTACTION,
				FCollisionShape::MakeBox(BoxHalfExtent),
				Params
			);
			
			float HitCheckTime = GetWorld()->GetGameState()->GetServerWorldTimeSeconds();

			TSet<AActor*> AlreadyProcessed;

			// Action channel은 팀별로 나누지 않기 때문에 맞은 대상의 팀을 검사해서 반영.
			for (const FHitResult& Hit : HitResults)
			{
				AActor* HitActor = Hit.GetActor();
				if (!HitActor || AlreadyProcessed.Contains(HitActor))
					continue;

				AlreadyProcessed.Add(HitActor);

				AWTCharacterBase* WTHitActor = Cast<AWTCharacterBase>(HitActor);
				AWTCharacterBase* OwnerActor = Cast<AWTCharacterBase>(HitActor ? HitActor->GetOwner() : nullptr);
				IWTInteractableByAttack* Interface = Cast<IWTInteractableByAttack>(Hit.GetActor());

				if (WTHitActor && WTHitActor->GetTeam() != this->GetTeam())
				{
					ServerRPCAttackHit(Hit, HitCheckTime);
					UE_LOG(LogTemp, Log, TEXT("Hit: %s"), *HitActor->GetName());
				}
				else if (OwnerActor && OwnerActor->GetTeam() != this->GetTeam())
				{
					ServerRPCAttackHit(Hit, HitCheckTime);
					UE_LOG(LogTemp, Log, TEXT("Hit (Owner): %s"), *OwnerActor->GetName());
				}
				else if (Interface)
				{
					UE_LOG(LogTemp, Warning, TEXT("Actor"));

					// 피격당한 액터가 공격 상호작용 가능한 액터일 때
					if (Interface && Interface->GetInteractableActorType() == AWTBreakableBlockActor::StaticClass())
					{
						ServerRPCAttackHit(Hit, HitCheckTime);
					}
				}
			}

#if ENABLE_DRAW_DEBUG
			for (const FHitResult& Hit : HitResults)
			{
				DrawDebugBox(GetWorld(), BoxCenter, BoxHalfExtent, Rotation, FColor::Green, false, 2.0f);
			}
			if (!HitDetected)
			{
				DrawDebugBox(GetWorld(), BoxCenter, BoxHalfExtent, Rotation, FColor::Red, false, 2.0f);
			}
#endif
		}
	}
	else
	{
		// 디폴트 원거리 공격 로직
		ServerRPCSpawnProjectile(this);
	}
}

float AWTCharacterBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (!HasAuthority())
	{
		return 0.0f;
	}

	// 무적 상태이면 데미지 무시
	if (bIsInvincible)
	{
		UE_LOG(LogTemp, Log, TEXT("%s is invincible, ignoring damage."), *GetName());
		return 0.0f;
	}

	const float ReturnDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	
	if (IsNetMode(NM_DedicatedServer))
	{
		float MyCurrentHp = Stat->GetCurrentHp();
		AWTCharacterBase* WTCauser = Cast<AWTCharacterBase>(DamageCauser);
		if (MyCurrentHp < DamageAmount)
		{
			WTCauser->GetPlayerState<AWTPlayerState>()->ResultInfo.DamageAmount += MyCurrentHp;
		}
		else
		{
			WTCauser->GetPlayerState<AWTPlayerState>()->ResultInfo.DamageAmount += DamageAmount;
		}
	}

	Stat->ApplyDamage(DamageAmount);
	
	return ReturnDamage;
}

void AWTCharacterBase::FlashCharRed()
{
	if (CharColorMat)
	{
		CharColorMat->SetVectorParameterValue(TEXT("CharColor"), FLinearColor::Red);
		// 기존 타이머 클리어
		GetWorldTimerManager().ClearTimer(ColorRestoreTimerHandle);
		// 0.5초 뒤 복구
		GetWorldTimerManager().SetTimer(
			ColorRestoreTimerHandle,
			this, &AWTCharacterBase::RestoreCharColor,
			0.3f, false
		);
	}
}

void AWTCharacterBase::SetOverlayBarNickName(FString InNameString)
{
	if (OverlayBar)
	{
		OverlayBar->SetNickname(InNameString);
	}
}

void AWTCharacterBase::RestoreCharColor()
{
	if (CharColorMat)
	{
		CharColorMat->SetVectorParameterValue(TEXT("CharColor"), FLinearColor::Black);
	}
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

	UE_LOG(LogTemp, Log, TEXT("ConfigureProjectile"));
	AWTCharacterBase* ProjectileOwner = Cast<AWTCharacterBase>(Projectile->GetOwner());
	Projectile->SetOwner(ProjectileOwner);

	// IWTProjectileInterface를 통해 데미지와 최대 범위를 설정
	if (IWTProjectileInterface* ProjectileInterface = Cast<IWTProjectileInterface>(Projectile))
	{
		ProjectileInterface->SetMaxRange(ProjectileOwner->Stat->GetTotalStat().AttackRange * 100); // cm -> m
		ProjectileInterface->SetDamage(ProjectileOwner->Stat->GetTotalStat().AttackDamage);
	}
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

	// 원거리 공격 대기 끝 → 로컬 공격 버튼 켜기
	if (IsLocallyControlled())
	{
		if (auto* WTPC = Cast<IWTPlayerControllerInterface>(GetController()))
		{
			if (!bForceAttackUIDisabled)
			{
				WTPC->SetAttackWidgetInput(true);
			}
		}
	}
}

void AWTCharacterBase::SpawnProjectile(AWTCharacterBase* CharacterToPlay)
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
			UE_LOG(LogTemp, Warning, TEXT("Spawned Projectile Owner: %s"), *SpawnedProjectile->GetOwner()->GetName());
			AWTProjectile* MyProjectile = Cast<AWTProjectile>(SpawnedProjectile);
			if (MyProjectile)
			{
				ConfigureProjectile(MyProjectile);
			}
		}
	}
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

	// 무적 상태일 때 스킬 입력 무시
	if (bIsInvincible)
	{ 
		return;
	}
	
	// 에너지 체크 (필요시, 예를 들어 최대 에너지가 요구된다면)
	if (Stat->GetCurrentEnergy() < Stat->GetTotalStat().MaxEnergy)
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s %s"), Log_GetLocalRole, Log_GetFuncName, TEXT("Low Energy"));
		return;
	}

	if (HasAuthority())
	{
		// 이미 시전 중이거나 쿨다운이면 조기 탈출
		// (여기선 아직 MOVE_None을 걸지 않았으므로 안전)
		if (bIsSkillCasting || bIsSkillOnCooldown)
		{
			UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("SkillCasting Or SkillCooldown"));
			return;
		}
	}

	bCanSkill = false;

	// 로컬/서버 공통으로 캐스팅 플래그 ON (클라 Attack 타이머 가드용)
	bIsSkillCasting = true;

	// 새 스킬 시작 시, 이전 보류 플래그는 정리
	bPendingRestoreMovement = false;

	// 이동 즉시 정지 + None 고정
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->StopMovementImmediately();
		Move->SetMovementMode(EMovementMode::MOVE_None);
	}

	// 1) 기존 회전 저장
	CachedOriginalRotation = GetActorRotation();

	if (HasAuthority())
	{
		// 에너지 소모
		float Consumed = ConsumeSkillEnergy(Stat->GetTotalStat().MaxEnergy);

		UE_LOG(LogWTNetwork, Log, TEXT("%s - complete Consume Energy"), Log_GetFuncName);

		// 스킬 캐스팅 상태로 전환 및 이동 정지
		bIsSkillCasting = true;

		// 2) 목표 방향 계산
		FRotator TargetRotation = CachedOriginalRotation;
		FVector RemoteLocation;	// 스킬 인디케이터 사용으로 인해 스킬 영역 생성 위치를 동기화 해야하는 경우	(디센트, 매드)
		FRotator RemoteRotation;	// 스킬 버튼 드래그 사용으로 인해 스킬 시전 시에 캐릭터 방향 동기화 해야하는 경우 (리코, 슬리)
		if (IWTPlayerControllerInterface* WTPC = Cast<IWTPlayerControllerInterface>(GetController()))
		{
			if (IsUsingSkillIndicator() || IsUsingPortalIndicator())	// 디센트, 매드, 포스
			{	
				RemoteLocation = WTPC->GetCachedSkillRemote();	// 스킬 인디케이터 사용하는 캐릭터 (디센트, 매드)

				// (스킬 시전 위치에 따라서 바라보는 방향 조절이 필요한 경우)
				TargetRotation = UKismetMathLibrary::FindLookAtRotation(
					GetActorLocation(), RemoteLocation
				);

				TargetRotation.Pitch = 0;
				TargetRotation.Roll = 0;
			}
			else if(IsUsingSkillJoystick()) // 리코, 슬리
			{
				RemoteRotation.Pitch = WTPC->GetCachedSkillRemote().X;
				RemoteRotation.Roll = WTPC->GetCachedSkillRemote().Y;
				RemoteRotation.Yaw = WTPC->GetCachedSkillRemote().Z;

				TargetRotation = RemoteRotation;
			}
		}

		// 3) 회전 적용
		SetActorRotation(TargetRotation);

		// SkillActionEnd 함수의 내용.서버 최적화를 위해 몽타주 델리게이트에서 분리시킴.
		FTimerHandle SkillAnimTimerHandle;
		GetWorldTimerManager().SetTimer(SkillAnimTimerHandle,
			FTimerDelegate::CreateWeakLambda(this, [this] {
				bIsSkillCasting = false;

				if (UCharacterMovementComponent* Move = GetCharacterMovement())
				{
					if (bPendingRestoreMovement || bCanAttack)
					{
						// 공격이 이미 끝났거나(= bCanAttack true),
						// 공격이 끝나며 복구를 보류해둔 경우(= bPendingRestoreMovement true)
						Move->SetMovementMode(MOVE_Walking);
						bPendingRestoreMovement = false;
					}
					// else: 아직 공격 타이머가 진행 중이면 여기선 복구하지 않음
				}

				StartSkillCooldown();
				}),
			SkillTime, false);

		// 애니메이션 및 스킬영역 생성 동기화
		IWTPlayerControllerInterface* WTPC = Cast<IWTPlayerControllerInterface>(GetController());
		UE_LOG(LogTemp, Warning, TEXT("ServerSkill- Controller CachedSkillRemote set to: %s"), *RemoteLocation.ToString());
		
		for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
		{
			// 스킬 시전한 플레이어 제외. HasAuthority 분기로 처리
			if (PlayerController && GetController() != PlayerController)
			{
				AWTCharacterBase* OtherPlayer = Cast<AWTCharacterBase>(PlayerController->GetPawn());
				if (OtherPlayer)
				{
					if (IsUsingSkillIndicator())
					{
						OtherPlayer->ClientRPCPlaySkillUseIndicator(this, RemoteLocation);
						// 인디케이터를 사용한 영역 자체를 이 함수에서 생성.
					}
					else
					{
						OtherPlayer->ClientRPCPlaySkillAnimation(this);
						// 인디케이터 사용하지 않으면 애니메이션만 재생.
					}
				}
			}
		}

		if (GetNetMode() == NM_DedicatedServer)
		{
			// 애님 노티파이가 서버에서 수행되지 않는 사유로 인해 타이머로 호출.
			FTimerHandle AnimNotifyHandle;
			GetWorldTimerManager().SetTimer(AnimNotifyHandle,
				FTimerDelegate::CreateWeakLambda(this, [this] {
					SkillHitCheck();
					}),
				SkillAnimNotifyTime, false);
		}
	}

	if (GetNetMode() != NM_DedicatedServer)
	{
		// 클라이언트 및 리슨에서 추가로 실행되어야 하는 구문
		// 클라이언트에서 스킬 시전한 플레이어는, 로컬에서 바로 재생.
		float CurrentClientTime = GetWorld()->GetTimeSeconds();

		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);

		// 스킬 수행
		ServerRPCSkill(CurrentClientTime);

		// 몽타주 재생
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance && SkillActionMontage)
		{
			AnimInstance->StopAllMontages(0.0f);
			AnimInstance->Montage_Play(SkillActionMontage, SkillPlayRate);
		}

		if (GetNetMode() == NM_Client)
		{
			// 최적화를 위해 로컬에서는 직접 타이머로 호출.
			FTimerHandle AnimNotifyHandle;
			GetWorldTimerManager().SetTimer(AnimNotifyHandle,
				FTimerDelegate::CreateWeakLambda(this, [this] {
					ExecuteSkill();
					}),
				SkillAnimNotifyTime, false);

		}

		// Movement Mode 복원 타이머 호출.
		FTimerHandle SkillAnimTimerHandle;
		GetWorldTimerManager().SetTimer(SkillAnimTimerHandle,
			FTimerDelegate::CreateWeakLambda(this, [this] {
				bIsSkillCasting = false;

				if (UCharacterMovementComponent* Move = GetCharacterMovement())
				{
					if (bPendingRestoreMovement || bCanAttack)
					{
						Move->SetMovementMode(MOVE_Walking);
						bPendingRestoreMovement = false;
					}
				}
				}),
			SkillTime, false);

		PlaySkillSound();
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

void AWTCharacterBase::PlaySkillAnimation(AWTCharacterBase* CharacterToPlay)
{
	UAnimInstance* AnimInstance = CharacterToPlay->GetMesh()->GetAnimInstance();
	if (AnimInstance && CharacterToPlay->SkillActionMontage)
	{
		AnimInstance->StopAllMontages(0.0f);
		AnimInstance->Montage_Play(CharacterToPlay->SkillActionMontage, CharacterToPlay->SkillPlayRate);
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
		
		FVector SpawnLocation;

		if (IsUsingSkillIndicator())
		{	// 스킬 인디케이터를 사용하는 캐릭터는 로컬 컨트롤러에서 동기화를 거친 위치 사용
			if (IWTPlayerControllerInterface* WTPC = Cast<IWTPlayerControllerInterface>(GetController())) 
			{
				SpawnLocation = WTPC->GetCachedSkillRemote();
			}
		}
		else
		{	// 스킬 인디케이터 사용하지 않는 캐릭터는 본인의 위치에서 소환.
			SpawnLocation = GetActorLocation();
		}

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
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		if (bPendingRestoreMovement || bCanAttack)
		{
			Move->SetMovementMode(MOVE_Walking);
			bPendingRestoreMovement = false;
		}
		// else: 공격이 아직 진행 중이면 공격 종료 타이머가 알아서 복구
	}

	// 스킬 쿨타임 적용 (기본 스탯의 값 사용)
	StartSkillCooldown();
}

void AWTCharacterBase::SetSkillCooldownWidget(UWTSkillCooldownWidget* InCooldownWidget)
{
	SkillCooldownWidgetInstance = InCooldownWidget;
	if (SkillCooldownWidgetInstance)
	{
		// 이벤트 델리게이트를 바인딩하여, 스킬 쿨다운 시작, 업데이트, 종료 시 HUD 위젯이 갱신되도록 함
		OnSkillCooldownStarted.AddUObject(SkillCooldownWidgetInstance, &UWTSkillCooldownWidget::OnSkillCooldownStartedHandler);
		OnSkillCooldownUpdated.AddUObject(SkillCooldownWidgetInstance, &UWTSkillCooldownWidget::OnSkillCooldownUpdatedHandler);
		OnSkillCooldownFinished.AddUObject(SkillCooldownWidgetInstance, &UWTSkillCooldownWidget::OnSkillCooldownFinishedHandler);
	}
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
// Teleport Section
//========================================================================================================================

void AWTCharacterBase::TeleportThroughPortal(AWTForcePortal* EnteredPortal)
{
	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("TeleportThroughPortal called on %s with EnteredPortal: %s"), *GetName(), *EnteredPortal->GetName());

		// 이미 텔레포트가 실행 중이면 재호출 방지
		if (!bCanTeleport)
		{
			UE_LOG(LogTemp, Warning, TEXT("Teleport blocked: already teleported, waiting for reset."));
			return;
		}
		bCanTeleport = false;

		// 'EnteredPortal'의 페어링 포탈을 이용 (AWTForcePortal 클래스에 PairedPortal 멤버 혹은 GetPairedPortal() 함수 구현 필요)
		AWTForcePortal* TargetPortal = EnteredPortal->GetPairedPortal();
		if (TargetPortal)
		{
			FVector TargetLocation = TargetPortal->GetActorLocation();
			// 캐릭터의 높이는 유지
			TargetLocation.Z = GetActorLocation().Z;
			UE_LOG(LogTemp, Log, TEXT("Teleporting to location: %s"), *TargetLocation.ToString());
			SetActorLocation(TargetLocation);
			SetActorRotation(TargetPortal->GetActorRotation());
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("TargetPortal is NULL, cannot teleport."));
		}

		// 텔레포트 후 5초 후에 다시 텔레포트 가능하도록 재설정
		FTimerHandle TeleportCooldownHandle;
		GetWorldTimerManager().SetTimer(TeleportCooldownHandle, this, &AWTCharacterBase::ResetTeleport, 5.0f, false);
	}
}

void AWTCharacterBase::ResetTeleport()
{
	bCanTeleport = true;
	UE_LOG(LogTemp, Log, TEXT("%s: Teleport reset."), *GetName());
}

//========================================================================================================================
// Dead Section
//========================================================================================================================

void AWTCharacterBase::SetDead()
{
	if (HasAuthority()) 
	{
		// 부활 플래그 초기화
		bInstantResurrected = false;

		// 충돌 비활성화
		this->SetActorEnableCollision(false);
		
		// 다른 플레이어에게 이 캐릭터의 죽음을 알림
		//for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
		//{
		//	if (PlayerController && GetController() != PlayerController)	// 죽음 당사자 플레이어 제외. 
		//	{
		//		AWTCharacterBase* OtherPlayer = Cast<AWTCharacterBase>(PlayerController->GetPawn());
		//		if (OtherPlayer)
		//		{
		//			//OtherPlayer->ClientRPCDead(this);
		//		}
		//	}
		//}

		// 현재 위치를 저장 (죽은 위치)
		SavedDeadLocation = GetActorLocation();

		// PlayerGrave을 스폰하여 부활 처리를 위한 델리게이트 연결
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		PlayerGrave = GetWorld()->SpawnActor<AWTPlayerGrave>(
			AWTPlayerGrave::StaticClass(), SavedDeadLocation, FRotator::ZeroRotator, SpawnParams);

		if (PlayerGrave)
		{
			// PlayerGrave가 소멸할 때 OnRespawnTimeExpired()를 호출하도록 바인딩
			PlayerGrave->OnExpired.AddDynamic(this, &AWTCharacterBase::OnRespawnTimeExpired);
		}
	}

	if (!IsNetMode(NM_DedicatedServer))
	{	// 클라이언트에서 처리할 수 있는 것은 RPC 를 거치지 않고 수행.
		UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
		APlayerController* PC = Cast<APlayerController>(GetController());
		if (PC)
		{
			this->DisableInput(PC);
			if (AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC))
			{
				WTPC->SetAttackWidgetInput(false);
				WTPC->SetSkillWidgetInput(false);
				WTPC->SetMoveWidgetInput(false);

				WTPC->AddRespawnProgressBar();

				SetForceAttackUIDisabled(true);
			}

			FTimerHandle ControllerHandle;
			GetWorldTimerManager().SetTimer(ControllerHandle, FTimerDelegate::CreateLambda([this]
				{
					APlayerController* PC = Cast<APlayerController>(GetController());
					this->EnableInput(PC);
					if (AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC))
					{
						WTPC->SetAttackWidgetInput(true);
						WTPC->SetSkillWidgetInput(true);
						WTPC->SetMoveWidgetInput(true);

						SetForceAttackUIDisabled(false);
					}
					UE_LOG(LogTemp, Log, TEXT("Controller Timer"));
				}), RespawnTime, false);
		}
		
		// 이동 및 회전 입력을 막기 위해 이동 모드를 None으로 설정
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);

		// 죽음 애니메이션 재생
		PlayDeadAnimation();

		// 충돌
		SetActorEnableCollision(false);
		GetCharacterMovement()->GravityScale = 0.0f; // 멀티 환경에서 땅속으로 꺼지는 문제 방지용. 추후 확인 필요

		// UI 숨김
		if (OverlayBar)
		{
			OverlayBar->SetVisibility(ESlateVisibility::Hidden);
		}

		//// Respawn Bar 위젯 뷰포트에 추가
		//if (PC)
		//{
		//	AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC);
		//	if (WTPC)
		//	{
		//		WTPC->AddRespawnProgressBar();
		//	}
		//}
	}
}

void AWTCharacterBase::PlayDeadAnimation()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && DeadMontage)
	{
		this->SetActorEnableCollision(true);
		AnimInstance->StopAllMontages(0.0f);
		AnimInstance->Montage_Play(DeadMontage, 1.0f);
		float DeadAnimTime = DeadMontage->GetPlayLength();

		// 타이머 콜백: 부활 플래그가 false일 때만 캐릭터를 숨깁니다.
		GetWorldTimerManager().SetTimer(DeadAnimEndHandle,
			FTimerDelegate::CreateWeakLambda(this, [this] {
				if (!bInstantResurrected)
				{
					this->SetActorHiddenInGame(true);
				}
				GetCharacterMovement()->GravityScale = 1.0f; // 중력 원래대로
				}),
			DeadAnimTime, false);

		UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	}
}

// 기본 부활 처리 (Grave의 OnExpired로 호출)
void AWTCharacterBase::OnRespawnTimeExpired()
{
	// 즉시 부활 처리가 이미 이루어졌으면 추가 작업하지 않음
	if (bInstantResurrected)
	{
		UE_LOG(LogTemp, Log, TEXT("OnRespawnTimeExpired() skipped due to instant resurrection."));
		return;
	}

	UE_LOG(LogTemp, Log, TEXT("OnRespawnTimeExpired() called on server."));

	// 캐스팅 성공 여부로 Player와 NonPlayer 구분
	AWTCharacterPlayer* PlayableCharacter = Cast<AWTCharacterPlayer>(this);
	if (PlayableCharacter)
	{
		UE_LOG(LogTemp, Log, TEXT("Casting success"));

		// 플레이어 부활 위치를 지정하는 로직
		IWTGameInterface* GameMode = GetWorld()->GetAuthGameMode<IWTGameInterface>();
		const FTransform NewLocation = GameMode->GetPlayerStartTransform(GetTeam());

		APawn* Pawn = this;
		if (Pawn)
		{
			Pawn->SetActorTransform(NewLocation);
		}
	}
	else
	{	// 플레이어 캐릭터가 아닌 경우(예: AI 등)는 기존 로직대로 부활 처리
		// 넌플레이어: 죽은 자리(SavedDeadLocation)에서 부활
		SetActorLocation(SavedDeadLocation);
	}

	// 이동 상태 및 물리 상태 초기화
	if (GetCharacterMovement())
	{
		UE_LOG(LogTemp, Log, TEXT("Character respawned and restored to idle state."));
		// 즉시 이동 정지하고 걷기 모드로 전환
		GetCharacterMovement()->StopMovementImmediately();
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
		bMovementLocked = false;
	}

	// 스테이터스 복원
	Stat->SetHp(Stat->GetBaseStat().MaxHp);	
	GetCharacterMovement()->MaxWalkSpeed = Stat->GetBaseStat().MovementSpeed;

	// 충돌 및 가시성 복원
	this->SetActorEnableCollision(true);
	this->SetActorHiddenInGame(false);

	// 다른 플레이어에게 이 캐릭터의 부활을 알림
	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		AWTCharacterBase* OtherPlayer = Cast<AWTCharacterBase>(PlayerController->GetPawn());
		if (OtherPlayer)
		{
			OtherPlayer->ClientRPCRespawn(this);
		}
	}

	// 부활 후 무적 상태 활성화
	EnableInvincibility();
	UE_LOG(LogTemp, Log, TEXT("Character respawned at playerstart."));
}

// Sig 스킬 등이 호출할 수 있는 즉시 부활 함수
void AWTCharacterBase::InstantRespawn()
{
	// 즉시 부활 플래그 설정
	bInstantResurrected = true;

	// 제자리에서 부활하도록 설정
	SetActorLocation(SavedDeadLocation);

	// 이동 상태 및 물리 상태 초기화
	if (GetCharacterMovement())
	{
		UE_LOG(LogTemp, Log, TEXT("Character respawned and restored to idle state."));

		// 즉시 이동 정지하고 걷기 모드로 전환
		GetCharacterMovement()->StopMovementImmediately();
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
		bMovementLocked = false;
	}

	// 스테이터스 복원
	Stat->SetHp(Stat->GetBaseStat().MaxHp);
	GetCharacterMovement()->MaxWalkSpeed = Stat->GetBaseStat().MovementSpeed;

	// 충돌 및 가시성 복원
	this->SetActorEnableCollision(true);
	this->SetActorHiddenInGame(false);

	// 자신을 포함한 모든 플레이어에게 이 캐릭터의 부활을 알림
	for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
	{
		AWTCharacterBase* OtherPlayer = Cast<AWTCharacterBase>(PlayerController->GetPawn());
		if (OtherPlayer)
		{
			OtherPlayer->ClientRPCRespawn(this);
		}
	}

	// 부활 후 무적 상태 활성화
	EnableInvincibility();

	UE_LOG(LogTemp, Log, TEXT("%s has been instantly respawned."), *GetName());
}

//========================================================================================================================
// Invincible Section
//========================================================================================================================

void AWTCharacterBase::EnableInvincibility()
{
	bIsInvincible = true;

	if (InvincibilitySphere)
	{
		InvincibilitySphere->SetHiddenInGame(false);

		// 머터리얼 적용
		UMaterialInstance* InvincibleMaterial = LoadObject<UMaterialInstance>(nullptr, TEXT("/Game/WTIIN/MaterialLibrary/MI_Invincible.MI_Invincible"));
		if (InvincibleMaterial)
		{
			InvincibilitySphere->SetMaterial(0, InvincibleMaterial);
		}
	}

	// 3초 후 무적 상태 해제
	GetWorldTimerManager().SetTimer(InvincibilityTimerHandle, this, &AWTCharacterBase::DisableInvincibility, 3.0f, false);
}

void AWTCharacterBase::DisableInvincibility()
{
	bIsInvincible = false;

	if (InvincibilitySphere)
	{
		InvincibilitySphere->SetHiddenInGame(true);
	}
}

//========================================================================================================================
// Rewind Section
//========================================================================================================================

void AWTCharacterBase::RewindToState_Implementation(const FWTRewindState& RewindState)
{
	if (UWTRewindComponent* RewindComp = FindComponentByClass<UWTRewindComponent>())
	{
		GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);
		GetWorldTimerManager().SetTimer(DeadAnimEndHandle,
			FTimerDelegate::CreateWeakLambda(this, [this] {
				GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
				}),
			3.0f, false);

		FWTRewindState ModifiedState = RewindState;
		RewindComp->StartRewind(ModifiedState);
		float RewindTime = RewindComp->GetRewindTime();

		GetCapsuleComponent()->SetCollisionResponseToChannel(CCHANNEL_WTREDTEAMPAWNCHANNEL, ECR_Ignore);
		GetCapsuleComponent()->SetCollisionResponseToChannel(CCHANNEL_WTBLUETEAMPAWNCHANNEL, ECR_Ignore);
		
		TWeakObjectPtr<AWTCharacterBase> WeakThis(this);
		FTimerHandle CollisionHandle;
		GetWorldTimerManager().SetTimer(CollisionHandle, FTimerDelegate::CreateLambda([WeakThis] {
			if (!WeakThis.IsValid()) return;
			WeakThis->GetCapsuleComponent()->SetCollisionResponseToChannel(CCHANNEL_WTREDTEAMPAWNCHANNEL, ECR_Block);
			WeakThis->GetCapsuleComponent()->SetCollisionResponseToChannel(CCHANNEL_WTBLUETEAMPAWNCHANNEL, ECR_Block);
			}), RewindTime, false);

		for (APlayerController* PlayerController : TActorRange<APlayerController>(GetWorld()))
		{
			AWTCharacterBase* OtherPlayer = Cast<AWTCharacterBase>(PlayerController->GetPawn());
			if (OtherPlayer)
			{
				OtherPlayer->ClientRPCRewind(this);
			}
		}
	}
	else
	{
		// 컴포넌트가 없으면 즉시복원
		SetActorLocation(RewindState.Location);
		SetActorRotation(RewindState.Rotation);
		if (UWTCharacterStatComponent* StatComp = FindComponentByClass<UWTCharacterStatComponent>())
		{
			StatComp->SetHp(RewindState.HP);
		}
	}
}

void AWTCharacterBase::RewindMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (!bInterrupted)
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance && Montage == RewindMontage)
		{
			FAlphaBlend LoopingBlend;
			LoopingBlend.SetBlendTime(0.25f);
			LoopingBlend.SetBlendOption(EAlphaBlendOption::Linear);
			RewindMontage->BlendIn = LoopingBlend;
			RewindMontage->BlendOut = LoopingBlend;
			
			AnimInstance->Montage_Play(RewindMontage, 2.0f);

			FOnMontageEnded EndDelegate = FOnMontageEnded::CreateUObject(this, &AWTCharacterBase::RewindMontageEnded);
			AnimInstance->Montage_SetEndDelegate(EndDelegate, RewindMontage);
		}
	}
}

void AWTCharacterBase::LockMovement()
{
	bMovementLocked = true;
	GetCharacterMovement()->DisableMovement();
	GetCharacterMovement()->StopMovementImmediately();
}

void AWTCharacterBase::UnlockMovement()
{
	bMovementLocked = false;
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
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
}

void AWTCharacterBase::DisableController()
{	
	// Rewind 스킬 전용
	if (!IsLocallyControlled()) return;

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->PlayerInput->FlushPressedKeys();
		FSlateApplication::Get().ReleaseAllPointerCapture();
		DisableInput(PC);
		if (auto* WTPC = Cast<IWTPlayerControllerInterface>(PC))
		{
			WTPC->SetAttackWidgetInput(false);
			WTPC->SetSkillWidgetInput(false);
			WTPC->SetMoveWidgetInput(false);
			SetForceAttackUIDisabled(true);
		}

		// this 대신 약한 참조를 캡처
		TWeakObjectPtr<AWTCharacterBase> WeakThis(this);

		// 멤버 핸들 사용
		GetWorldTimerManager().SetTimer(
			DisableControllerTimerHandle,
			FTimerDelegate::CreateLambda([WeakThis]() {
				if (!WeakThis.IsValid()) return;  // 이미 파괴되었으면 아무것도 안 함

				AWTCharacterBase* Self = WeakThis.Get();
				if (Self->IsLocallyControlled())
				{
					if (APlayerController* LocalPC = Cast<APlayerController>(Self->GetController()))
					{
						Self->EnableInput(LocalPC);
						if (auto* WTPC2 = Cast<IWTPlayerControllerInterface>(LocalPC))
						{
							WTPC2->SetAttackWidgetInput(true);
							WTPC2->SetSkillWidgetInput(true);
							WTPC2->SetMoveWidgetInput(true);
							Self->SetForceAttackUIDisabled(false);
						}
					}
				}

				UE_LOG(LogTemp, Log, TEXT("Enable Input"));
				}),
			3.0f,
			false
		);
	}
}

void AWTCharacterBase::UpdateIndicatorColors()
{
	// 내 캐릭터의 PlayerState에서 팀 정보를 꺼냄.
	IWTPlayerStateInterface* WTPlayerState = Cast<IWTPlayerStateInterface>(GetPlayerState());
	if (!WTPlayerState) return;

	uint8 OwnerTeam = WTPlayerState->GetTeam();
	uint8 LocalTeam = GetLocalPlayerTeam();  // 로컬 Pawn 전용 함수 사용

	if (LocalTeam == 255)
	{
		// 아직 로컬 플레이어의 팀이 제대로 복제되지 않은 상태이므로, 갱신 보류
		return;
	}

	FLinearColor ChosenColor = FLinearColor::White;
	if (OwnerTeam == LocalTeam)
	{
		// 같은 팀
		ChosenColor = FLinearColor(0.f, 0.f, 1.f);
	}
	else
	{
		// 적팀 → 빨강
		ChosenColor = FLinearColor(1.f, 0.f, 0.f);
	}

	// 같은 팀
	if (IsLocallyControlled())
		// 소유자(내 캐릭터) → 초록
		ChosenColor = FLinearColor(0.f, 1.f, 0.f);

	// UI 업데이트
	if (FootIndicator)   FootIndicator->UpdateColor(ChosenColor);
	if (LookIndicator)   LookIndicator->UpdateColor(ChosenColor);
	if (OverlayBar && OverlayBar->HpBar) OverlayBar->HpBar->SetBarColor(ChosenColor);
}

void AWTCharacterBase::UpdateSkillCooldownWidget()
{
	float Elapsed = GetWorld()->GetTimeSeconds() - SkillCooldownStartTime;
	float Remaining = FMath::Max(Stat->GetTotalStat().SkillCooldown - Elapsed, 0.f);

	OnSkillCooldownUpdated.Broadcast(Remaining);

	if (Remaining <= 0.f)
	{
		GetWorld()->GetTimerManager().ClearTimer(SkillCooldownUpdateTimerHandle);
	}
}

//========================================================================================================================
// Button Logic Section 
//========================================================================================================================

bool AWTCharacterBase::CanCastSkillNow() const
{
	const bool bHasGauge = (Stat && Stat->GetCurrentEnergy() >= Stat->GetTotalStat().MaxEnergy);
	return bCanSkill && !bIsSkillCasting && !bIsKnockback && !bIsInvincible && bHasGauge;
}

void AWTCharacterBase::RefreshAttackUIButton()
{
	if (!IsLocallyControlled()) return;
	if (auto* WTPC = Cast<IWTPlayerControllerInterface>(GetController()))
	{
		const bool bEnable = bCanAttack && !bForceAttackUIDisabled;
		WTPC->SetAttackWidgetInput(bEnable);
	}
}

void AWTCharacterBase::SetForceAttackUIDisabled(bool bNew)
{
	bForceAttackUIDisabled = bNew;
	RefreshAttackUIButton();
}

//========================================================================================================================
// Replecation Section / 리플리케이션 섹션
//========================================================================================================================

void AWTCharacterBase::ClientRPCPlaySkillAnimation_Implementation(AWTCharacterBase* CharacterToPlay)
{
	PlaySkillAnimation(CharacterToPlay);
	CharacterToPlay->PlaySkillSound();
	FTimerHandle AnimNotifyHandle;
	GetWorldTimerManager().SetTimer(AnimNotifyHandle, FTimerDelegate::CreateLambda([=] {
		CharacterToPlay->ExecuteSkill();
		}), CharacterToPlay->SkillAnimNotifyTime, false);
}

void AWTCharacterBase::ClientRPCPlaySkillUseIndicator_Implementation(AWTCharacterBase* CharacterToPlay, FVector_NetQuantize SkillSpawnLocation)
{
	PlaySkillAnimation(CharacterToPlay);

	FTimerHandle AnimNotifyHandle;
	// ================================================
	// 아래 구문 함수화 할지 말지 상의 필요
	// 함수 오버로딩 vs 새로운 함수..
	GetWorldTimerManager().SetTimer(AnimNotifyHandle, FTimerDelegate::CreateLambda([=] {
		if (CharacterToPlay->GetWorld())
		{
			UMaterialInstance* BaseMaterial = LoadObject<UMaterialInstance>(
				nullptr, TEXT("/Game/WTIIN/MaterialLibrary/MI_SkillArea.MI_SkillArea")
			);

			if (!BaseMaterial)
			{
				UE_LOG(LogTemp, Error, TEXT("Failed to load material instance at runtime! Check asset path."));
				return;
			}

			float DesiredRadius = CharacterToPlay->GetSkillAreaRadius();
			float DesiredLifeTime = CharacterToPlay->GetSkillAreaLifeTime();
			FName DesiredEffect = CharacterToPlay->GetSkillAreaEffectType();

			FVector SpawnLocation = SkillSpawnLocation;
			FRotator SpawnRotation = CharacterToPlay->GetActorRotation();
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = CharacterToPlay;

			AWTSkillArea* SkillAreaActor = CharacterToPlay->GetWorld()->SpawnActor<AWTSkillArea>(
				AWTSkillArea::StaticClass(), SpawnLocation, SpawnRotation, SpawnParams
			);

			if (SkillAreaActor)
			{
				SkillAreaActor->InitializeSkillArea(CharacterToPlay, BaseMaterial, DesiredRadius, DesiredLifeTime, DesiredEffect);
			}

		}
		}), CharacterToPlay->SkillAnimNotifyTime, false);
	// ================================================
}

void AWTCharacterBase::ClientRPCPlayAttackAnimation_Implementation(AWTCharacterBase* CharacterToPlay)
{
	// Animation Setting
	float AttackDelay = CharacterToPlay->Stat->GetTotalStat().AttackDelay;
	float MontageLength = CharacterToPlay->AttackMontage->GetPlayLength();

	// 동적으로 AttackDelayFrameOffset을 계산
	float CalculatedAttackDelayFrameOffset = MontageLength / (AttackDelay * AttackDelay);

	float AttackSpeedRate = AttackDelay * CalculatedAttackDelayFrameOffset;
	float AttackEndTime = MontageLength / AttackSpeedRate;

	UAnimInstance* AnimInstance = CharacterToPlay->GetMesh()->GetAnimInstance();
	if (AnimInstance && CharacterToPlay->AttackMontage)
	{
		AnimInstance->StopAllMontages(0.0f);
		AnimInstance->Montage_Play(CharacterToPlay->AttackMontage, AttackSpeedRate);
	}

	CharacterToPlay->PlayAttackSound();

	if (AWTCharacterSley* SleyChar = Cast<AWTCharacterSley>(CharacterToPlay))
	{
		SleyChar->PlayAttackEffect();
		UE_LOG(LogWTNetwork, Log, TEXT("SleySpawnEffect"));
	}
	else if (AWTCharacterMad* MadChar = Cast<AWTCharacterMad>(CharacterToPlay))
	{
		MadChar->SpawnAttackEffect();
		UE_LOG(LogWTNetwork, Log, TEXT("MadSpawnEffect"));
	}
	else if (AWTCharacterTabi* TabiChar = Cast<AWTCharacterTabi>(CharacterToPlay))
	{
		TabiChar->PlayAttackEffect();
		UE_LOG(LogWTNetwork, Log, TEXT("TabiSpawnEffect"));
	}

	TArray<AActor*> ClusterActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWTBushCluster::StaticClass(), ClusterActors);
	for (AActor* Actor : ClusterActors)
	{
		if (auto* Cluster = Cast<AWTBushCluster>(Actor))
		{
			// 공격자(CharacterToPlay)가 해당 클러스터 안에 있는지 검사
			if (Cluster->ClusterVolume->IsOverlappingActor(CharacterToPlay))
			{
				// 공격자를 전달해야 올바르게 노출됨
				Cluster->RevealForAttack(CharacterToPlay, /*Duration=*/1.0f);
			}
		}
	}

	if (CharacterToPlay->Stat->GetTotalStat().AttackTypeFlag < 0.5)
	{
		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("Attack"));
	}
	else
	{	
		UE_LOG(LogWTNetwork, Log, TEXT("%s - %s"), Log_GetFuncName, TEXT("Projectile Attack"));
	}
}

void AWTCharacterBase::ClientRPCCooldown_Implementation(float CooldownTime)
{
	if (GetWorld())
	{
		// 쿨타임 타이머 시작
		UE_LOG(LogTemp, Log, TEXT("Skill cooldown started for %s: %f seconds"), *GetName(), CooldownTime);
		OnSkillCooldownStarted.Broadcast(CooldownTime);
		SkillCooldownStartTime = GetWorld()->GetTimeSeconds();
		GetWorld()->GetTimerManager().SetTimer(SkillCooldownUpdateTimerHandle, this, &AWTCharacterBase::UpdateSkillCooldownWidget, 0.1f, true);

		FTimerHandle Handle;
		GetWorldTimerManager().SetTimer(Handle, FTimerDelegate::CreateLambda([&] {
			}), CooldownTime, false);
	}
}

void AWTCharacterBase::ServerRPCAttackHit_Implementation(const FHitResult& HitResult, float HitCheckTime)
{	// 서버에서 검증하기 때문에 validate 함수 생략하였음.
	UE_LOG(LogWTNetwork, Log, TEXT("%s"), Log_GetFuncName);
	float AcceptCheckDistance = this->Stat->GetTotalStat().AttackRange * 100;
	UE_LOG(LogTemp, Log, TEXT("Accept Distance : %f"), AcceptCheckDistance);
	
	AActor* HitActor = HitResult.GetActor();
	if (::IsValid(HitActor))
	{
		const FVector HitLocation = HitResult.Location;
		const FBox HitBox = HitActor->GetComponentsBoundingBox();
		const FVector ActorBoxCenter = (HitBox.Min + HitBox.Max) * 0.5f;
		UE_LOG(LogTemp, Log, TEXT("Dist : %f"), FVector::Dist(HitLocation, ActorBoxCenter));
		if (FVector::Dist(HitLocation, ActorBoxCenter) <= (AcceptCheckDistance + 10.0f))	// 허용 범위에서 10cm 추가. 
		{
			if (AWTBreakableBlockActor* Block = Cast<AWTBreakableBlockActor>(HitActor))
			{
				Block->SetHitLocation(HitResult.ImpactPoint);
			}

			// 최종 확인 후 데미지를 전달하는 함수
			AttackHitConfirm(HitActor, HitResult);
		}
		else
		{
			UE_LOG(LogWTNetwork, Warning, TEXT("%s"), TEXT("HitTest Rejected!"));
		}
	}
}


void AWTCharacterBase::ServerRPCSpawnProjectile_Implementation(AWTCharacterBase* CharacterToPlay)
{
	SpawnProjectile(CharacterToPlay);
}

bool AWTCharacterBase::ServerRPCSkill_Validate(float SkillClientTime)
{
	return VerifySkill(SkillClientTime);
}

void AWTCharacterBase::ServerRPCSkill_Implementation(float SkillClientTime)
{
	Skill();
}


void AWTCharacterBase::ClientRPCDead_Implementation(AWTCharacterBase* DeadCharacter)
{
	// 이동 및 회전 입력을 막기 위해 이동 모드를 None으로 설정
	DeadCharacter->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_None);

	// 죽음 애니메이션 재생
	DeadCharacter->PlayDeadAnimation();

	// 충돌
	DeadCharacter->SetActorEnableCollision(false);
	DeadCharacter->GetCharacterMovement()->GravityScale = 0.0f;		// 멀티 환경에서 땅속으로 꺼지는 문제 방지용. 추후 확인 필요
	
	// UI 숨김
	if (DeadCharacter->OverlayBar)
	{
		DeadCharacter->OverlayBar->SetVisibility(ESlateVisibility::Hidden);
	}
}

void AWTCharacterBase::ClientRPCRespawn_Implementation(AWTCharacterBase* RespawnCharacter)
{
	// 죽음 애니메이션으로 인한 플레이어 숨김 타이머 취소
	GetWorldTimerManager().ClearTimer(RespawnCharacter->DeadAnimEndHandle);

	// 애니메이션 복원: DeadMontage 중지하여 Idle 상태로 전환
	if (RespawnCharacter->GetMesh() && RespawnCharacter->GetMesh()->GetAnimInstance())
	{
		RespawnCharacter->GetMesh()->GetAnimInstance()->StopAllMontages(0.1f);
	}

	// 플레이어 & UI 복원
	RespawnCharacter->SetActorEnableCollision(true);
	RespawnCharacter->SetActorHiddenInGame(false);

	if (RespawnCharacter->OverlayBar)
	{
		RespawnCharacter->OverlayBar->SetVisibility(ESlateVisibility::Visible);
	}

	RespawnCharacter->EnableInvincibility();

	if (RespawnCharacter->IsLocallyControlled())
	{
		APlayerController* PC = Cast<APlayerController>(GetController());
		if (PC)
		{
			this->EnableInput(PC);
			if (AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC))
			{
				WTPC->SetAttackWidgetInput(true);
				WTPC->SetSkillWidgetInput(true);
				WTPC->SetMoveWidgetInput(true);

				SetForceAttackUIDisabled(false);

				WTPC->EarlyRemoveRespawnProgressBar();
			}
		}
	}
}

bool AWTCharacterBase::VerifySkill(float SkillClientTime)
{
	if (LastSkillTime <= 0.0f)
	{
		return bCanSkill;
	}
	float ServerClientDiffTime = GetWorld()->GetTimeSeconds() - SkillTime;
	float SkillDiffTime = LastSkillTime - SkillTime + ServerClientDiffTime;
	LastSkillTime = GetWorld()->GetTimeSeconds();
	return bCanSkill && (SkillDiffTime >= Stat->GetTotalStat().SkillCooldown);
}

void AWTCharacterBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	CleanUpResources();
	Super::EndPlay(EndPlayReason);
}

void AWTCharacterBase::CleanUpResources()
{
	// 모든 타이머 Clear
	GetWorld()->GetTimerManager().ClearAllTimersForObject(this);

	//// 사용되고 있는 델리게이트 Clear
	//OnSkillCooldownStarted.Clear();
	//OnSkillCooldownUpdated.Clear();
	//OnSkillCooldownFinished.Clear();

	// 사용하고 있는 델리게이트 바인딩 Clear

	// PlayerGrave->OnExpired.RemoveDynamic(this, &AWTCharacterBase::OnRespawnTimeExpired);

}

void AWTCharacterBase::PlayAttackSound()
{
	if (IsLocallyControlled() && AttackSound)
	{
		UGameplayStatics::PlaySound2D(this, AttackSound);
	}
}

void AWTCharacterBase::PlaySkillSound()
{
	if (IsLocallyControlled() && SkillSound)
	{
		UGameplayStatics::PlaySound2D(this, SkillSound);
	}
}

void AWTCharacterBase::ClientRPCRewind_Implementation(AWTCharacterBase* CharacterToPlay)
{
	UAnimInstance* AnimInstance = CharacterToPlay->GetMesh()->GetAnimInstance();
	if (AnimInstance && CharacterToPlay->RewindMontage)
	{
		AnimInstance->StopAllMontages(0.0f);
		AnimInstance->Montage_Play(CharacterToPlay->RewindMontage, 2.0f);

		FOnMontageEnded EndDelegate = FOnMontageEnded::CreateUObject(CharacterToPlay, &AWTCharacterBase::RewindMontageEnded);
		AnimInstance->Montage_SetEndDelegate(EndDelegate, CharacterToPlay->RewindMontage);
	}

	CharacterToPlay->EnableInvincibility();
	if (CharacterToPlay->InvincibilitySphere)
	{
		CharacterToPlay->InvincibilitySphere->SetHiddenInGame(false); // 항상 보이도록 강제
	}
	CharacterToPlay->DisableController();
	CharacterToPlay->GetCapsuleComponent()->SetCollisionResponseToChannel(CCHANNEL_WTREDTEAMPAWNCHANNEL, ECR_Ignore);
	CharacterToPlay->GetCapsuleComponent()->SetCollisionResponseToChannel(CCHANNEL_WTBLUETEAMPAWNCHANNEL, ECR_Ignore);

	 // raw 포인터 대신 약한 참조로 캡쳐
    TWeakObjectPtr<AWTCharacterBase> WeakChar(CharacterToPlay);
    FTimerHandle CollisionHandle;
    GetWorldTimerManager().SetTimer(CollisionHandle, FTimerDelegate::CreateLambda([WeakChar]() {
        if (!WeakChar.IsValid()) return;
        AWTCharacterBase* Char = WeakChar.Get();
        Char->GetCapsuleComponent()->SetCollisionResponseToChannel(CCHANNEL_WTREDTEAMPAWNCHANNEL, ECR_Block);
        Char->GetCapsuleComponent()->SetCollisionResponseToChannel(CCHANNEL_WTBLUETEAMPAWNCHANNEL, ECR_Block);
        if (UAnimInstance* Anim = Char->GetMesh()->GetAnimInstance())
        {
            Anim->StopAllMontages(0.0f);
        }
    }), 3.0f, false);
}

void AWTCharacterBase::ClientRPCSleyAttackEffect_Implementation()
{
	if (UCharacterMovementComponent* MoveComp = this->GetCharacterMovement())
	{
		UE_LOG(LogTemp, Log, TEXT("ClientRPCSleyAttackEffect"));

		// 현재 이동 속도를 저장
		//float MaxWalkSpeed = MoveComp->MaxWalkSpeed;	// 이렇게 받으면 연속으로 맞았을 때 저하된 속도로 잘못 저장됨..!!! 아래 방법으로 수정. 추후 리팩토링 필수
		float OriginalSpeed = this->Stat->GetBaseStat().MovementSpeed;	// 이 방법으로 수정
		
		// 슬로우 비율만큼 감소시킨 속도로 설정 (예: 10% 감소면 0.9배)
		float NewSpeed = OriginalSpeed * (1.0f - 0.5f);  // 디버깅 위해서 임의로 수치 설정. 추후 수정 필요.
		MoveComp->MaxWalkSpeed = NewSpeed;

		GetWorldTimerManager().ClearTimer(SlowTimerHandle);

		// Duration 후에 원래 속도로 복구하는 타이머 설정
		GetWorld()->GetTimerManager().SetTimer(SlowTimerHandle, FTimerDelegate::CreateLambda([&, OriginalSpeed]()
			{
				if (UCharacterMovementComponent* LamdaMoveComp = this->GetCharacterMovement())
				{
					LamdaMoveComp->MaxWalkSpeed = OriginalSpeed;
					UE_LOG(LogTemp, Log, TEXT("Speed Reset"));
				}
				
			}), 10.0f, false);
	}
}