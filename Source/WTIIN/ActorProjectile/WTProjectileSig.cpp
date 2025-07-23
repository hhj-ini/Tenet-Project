// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTProjectileSig.h"
#include "Player/WTPlayerController.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "ActorSkill/WTSkillArea.h"
#include "ActorSkill/WTSigAttackEffect.h" 
#include "Net/UnrealNetwork.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

#define SIG_NAIAGARA TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile5.NS_Projectile5")
#define SIG_NAIAGARA_HIT TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile_Hit14.NS_Projectile_Hit14")

UMaterialInstance* AWTProjectileSig::StaticCachedBaseMaterial = nullptr;

AWTProjectileSig::AWTProjectileSig()
{
	//PrimaryActorTick.bCanEverTick = true;

	// 체공 시간
	FlightTime = 1.0f;

	// 중력 값 (Unreal 단위: cm/s²)
	Gravity = FVector(0.f, 0.f, -980.f);

	if (HasAuthority()) 
	{
		UE_LOG(LogTemp, Log, TEXT("AWTProjectileSig End"));
	}

	static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultMesh(TEXT("/Game/WTIIN/Model/Sig/Weapon/Sig_weapon.Sig_weapon"));
	if (DefaultMesh.Succeeded())
	{
		ProjectileMesh->SetStaticMesh(DefaultMesh.Object);
		ProjectileMesh->SetRelativeRotation(FRotator(0, 90, -70));
		ProjectileMesh->SetRelativeScale3D(FVector(0.3f));
	}

	// 컴포넌트 생성
	FireEffectComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FireEffect"));
	FireEffectComponent->SetupAttachment(RootComponent);
	FireEffectComponent->bAutoActivate = false;  // BeginPlay에서 활성화

	// 시스템 에셋 로드
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagaraRef(SIG_NAIAGARA);
	if (NiagaraRef.Succeeded())
	{
		FireEffectComponent->SetAsset(NiagaraRef.Object);
	}

	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> HitEffectRef(SIG_NAIAGARA_HIT);
	if (HitEffectRef.Succeeded())
	{
		HitEffect = HitEffectRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> AreaEffectRef(
		TEXT("/Game/WTIIN/Basic_VFX/Niagara/NS_Basic_5.NS_Basic_5")
	);
	if (AreaEffectRef.Succeeded())
	{
		AreaEffect = AreaEffectRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<USoundBase> ProjectileBreakSoundRef(TEXT("/Game/WTIIN/Sound/Character/Sig/Sig_ProjectileBreak.Sig_ProjectileBreak"));
	if (ProjectileBreakSoundRef.Succeeded())
	{
		ProjectileBreakSound = ProjectileBreakSoundRef.Object;
	}
}

void AWTProjectileSig::BeginPlay()
{
	Super::BeginPlay();

	// 이벤트 트리거—스폰 직후 이펙트 재생
	if (FireEffectComponent && FireEffectComponent->GetAsset())
	{
		FireEffectComponent->Activate(true);
	}

	// 첫 인스턴스에서만 로드하여 모든 발사체가 공유하도록 함.
	if (StaticCachedBaseMaterial == nullptr)
	{
		StaticCachedBaseMaterial = LoadObject<UMaterialInstance>(
			nullptr, TEXT("/Game/WTIIN/MaterialLibrary/MI_SkillArea.MI_SkillArea"));
		if (!StaticCachedBaseMaterial)
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to load CachedBaseMaterial in BeginPlay! Check asset path."));
		}
	}
	// 발사체 생성 시점의 위치 저장
	StartLocation = GetActorLocation();

	// TargetLocation은 외부에서 설정(Replicated)되어야 합니다.
	// 총 이동 거리 계산 (cm 단위)
	TotalDistance = (TargetLocation - StartLocation).Size();

	// 초기 속도 계산식
	InitialVelocity = (TargetLocation - StartLocation - 0.5f * Gravity * FlightTime * FlightTime) / FlightTime;

	// AccumulatedDistance로 이동 누적 처리
	AccumulatedDistance = 0.f;

	if (ProjectileSphere)
	{
		ProjectileSphere->OnComponentHit.RemoveDynamic(this, &AWTProjectile::OnHit);
		ProjectileSphere->OnComponentHit.AddDynamic(this, &AWTProjectileSig::OnHitSig);
	}

	if (HasAuthority())
	{
		UE_LOG(LogTemp, Log, TEXT("BeginPlay End"));
	}
}

void AWTProjectileSig::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 이미 충돌하여 처리된 경우 진행하지 않음.
	if (bHasHit) return;

	// 매 프레임 현재 ProjectileSpeed를 반영해 실제 이동한 거리 누적 (감속 효과가 반영됨)
	AccumulatedDistance += ProjectileSpeed * DeltaTime;

	// 전체 이동 거리 대비 누적 거리의 비율 (0 ~ 1)
	float u = AccumulatedDistance / TotalDistance;
	u = FMath::Clamp(u, 0.0f, 1.0f);

	// u에 기반하여 탄도 경로의 시간 파라미터 t (최종 FlightTime까지 선형 보간)
	float t = u * FlightTime;

	// 탄도 공식으로 새 위치 계산: 시작위치 + 초기속도*t + 0.5*Gravity*t^2
	FVector NewPosition = StartLocation + InitialVelocity * t + 0.5f * Gravity * t * t;
	SetActorLocation(NewPosition, true);
}

void AWTProjectileSig::SpawnHitEffect()
{
	if (HitEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			this,
			HitEffect,
			GetActorLocation(),  // 충돌 위치
			GetActorRotation()   // 표면 방향
		);
	}
}

void AWTProjectileSig::SpawnDamageArea()
{
	if (!StaticCachedBaseMaterial)
	{
		UE_LOG(LogTemp, Error, TEXT("StaticCachedBaseMaterial is null!"));
		return;
	}

	// 현재 발사체 위치에서 바닥(플레이어가 걷는 실제 지면)을 찾기 위한 라인 트레이스
	FVector CurrentLocation = GetActorLocation();
	FVector TraceStart = CurrentLocation;
	FVector TraceEnd = CurrentLocation - FVector(0.f, 0.f, 10000.f); // 충분히 큰 높이만큼 아래로

	FHitResult GroundHit;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	if (AActor* ProjectileOwner = GetOwner())
	{
		QueryParams.AddIgnoredActor(ProjectileOwner);
	}

	bool bHitGround = GetWorld()->LineTraceSingleByChannel(GroundHit, TraceStart, TraceEnd, ECC_Visibility, QueryParams);

	FVector SpawnLocation = bHitGround ? GroundHit.Location : CurrentLocation; // 바닥 위치가 있으면 그 위치, 없으면 현재 위치
	
	// 영역 스폰 파라미터 설정
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	FRotator SpawnRotation = FRotator::ZeroRotator;

	// 영역 액터 생성
	AWTSkillArea* DamageArea = GetWorld()->SpawnActor<AWTSkillArea>(
		AWTSkillArea::StaticClass(),
		SpawnLocation,
		SpawnRotation,
		SpawnParams
	);

	if (DamageArea)
	{
		// 영역 초기화: 반지름 300, 지속시간 1초, 효과 타입 "DoT"
		DamageArea->InitializeSkillArea(GetOwner(), StaticCachedBaseMaterial, 150.f, 2.f, FName("DoT"));
		DamageArea->SetActorHiddenInGame(true);

		FVector EffectLocation = SpawnLocation + FVector(0.f, 0.f, 10.f);

		if (AreaEffect)
		{
			// 1) 이펙트 스폰하면서 AutoDestroy=true
			UNiagaraComponent* AreaVFXComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
				this,
				AreaEffect,
				EffectLocation,
				FRotator::ZeroRotator,
				FVector(2.f),     // 스케일
				true,             // bAutoDestroy
				true              // bAutoActivate
			);

			if (AreaVFXComp)
			{
				// 혹시 모를 안전장치
				AreaVFXComp->SetAutoDestroy(true);

				// 완료 시점에 호출될 델리게이트 바인드
				AreaVFXComp->OnSystemFinished.AddDynamic(
					this,
					&AWTProjectileSig::OnAreaEffectFinished
				);
			}
		}
	}
}

void AWTProjectileSig::OnAreaEffectFinished(UNiagaraComponent* FinishedComponent)
{
	// 이펙트 재생 끝나면 컴포넌트 자체를 파괴
	FinishedComponent->DestroyComponent();
}

void AWTProjectileSig::OnHitSig(UPrimitiveComponent* HitComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (bHasHit) return;
	bHasHit = true;
	SetActorHiddenInGame(true);
	UE_LOG(LogTemp, Log, TEXT("OnHitSig"));

	AWTProjectileSig::SpawnHitEffect();

	if (GetNetMode() != ENetMode::NM_Client) 
	{
		AActor* MyOwner = GetOwner();
		UE_LOG(LogTemp, Warning, TEXT("OnHit Authority: %s"), HasAuthority() ? TEXT("Server") : TEXT("Client"));

		if (MyOwner)
		{
			UE_LOG(LogTemp, Warning, TEXT("OnHit: Projectile Owner: %s, Hit Actor: %s"), *MyOwner->GetName(), *OtherActor->GetName());
		}

		// 충돌한 대상이 유효하고, 발사체 자신 및 소유자가 아니라면
		if (OtherActor && OtherActor != this && OtherActor != MyOwner)
		{
			UE_LOG(LogTemp, Warning, TEXT("SpawnDamageArea Call"));
			
			APawn* ProjectileOwner = Cast<APawn>(MyOwner);
			AController* CauserController = ProjectileOwner->GetController();
		
			FVector AttackDir = (OtherActor->GetActorLocation() - GetActorLocation()).GetSafeNormal();
			UGameplayStatics::ApplyPointDamage(OtherActor, ProjDamage, AttackDir, Hit, CauserController, MyOwner, UDamageType::StaticClass());

			SpawnDamageArea();
			MulticastRPCSpawnArea();
			
			FTimerHandle DestroyTimerHandle;
			GetWorldTimerManager().SetTimer(DestroyTimerHandle, FTimerDelegate::CreateLambda([&] {
				Destroy();
				}), 0.1f, false);
			// 네트워크 레이턴시 고려해서 0.1 초 후에 서버에서 destroy 실행.
		}
	}

	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (OwnerPawn)
	{
		AController* Controller = OwnerPawn->GetController();
		if (Controller && Controller->IsLocalController())
		{
			if (ProjectileBreakSound)
			{
				UGameplayStatics::PlaySound2D(this, ProjectileBreakSound);
			}
		}
	}
}

void AWTProjectileSig::SetTargetLocation(FVector InVector)
{	// 타겟 위치 설정 함수. 서버에서 동기화함.
	TargetLocation = InVector;

	if (HasAuthority()) 
	{
		UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("SetTargetLocation End"));
	}
}

// Server Logic
void AWTProjectileSig::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(AWTProjectileSig, TargetLocation, COND_InitialOnly);
}

void AWTProjectileSig::MulticastRPCSpawnArea_Implementation()
{
	SpawnDamageArea();
}