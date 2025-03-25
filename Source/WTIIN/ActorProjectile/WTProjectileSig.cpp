// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTProjectileSig.h"
#include "Player/WTPlayerController.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "ActorSkill/WTSkillArea.h"
#include "ActorSkill/WTSigAttackEffect.h" 
#include "Net/UnrealNetwork.h"
#include "Physics/WTCollision.h"
#include "Components/SphereComponent.h"

UMaterialInstance* AWTProjectileSig::StaticCachedBaseMaterial = nullptr;

AWTProjectileSig::AWTProjectileSig()
{
	PrimaryActorTick.bCanEverTick = true;

	// 체공 시간
	FlightTime = 1.0f;

	// 중력 값 (Unreal 단위: cm/s²)
	Gravity = FVector(0.f, 0.f, -980.f);

	CurrentTime = 0.f;

	bSpawnArea = false;

	if (ProjectileSphere) 
	{
		ProjectileSphere->OnComponentHit.RemoveDynamic(this, &AWTProjectile::OnHit);
		ProjectileSphere->OnComponentHit.AddDynamic(this, &AWTProjectileSig::OnHitSig);
	}
	
	
	UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("constructor"));
}

void AWTProjectileSig::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("BeginPlay"));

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

	// 소유자(발사한 플레이어)의 컨트롤러에서 최종 어택 인디케이터 위치를 가져옵니다.
	// 최종 인디케이터 위치는 Sig의 AttackHitCheck에서 받아서 서버로 전해주는 방법으로 수정.

	UE_LOG(LogTemp, Warning, TEXT("SigAttackHitCheck: %s"), *TargetLocation.ToString());

	// 초기 속도 계산식
	InitialVelocity = (TargetLocation - StartLocation - 0.5f * Gravity * FlightTime * FlightTime) / FlightTime;
	CurrentTime = 0.f;
}

void AWTProjectileSig::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 이미 충돌하여 처리된 경우 더 이상 진행하지 않음.
	if (bHasHit) return;

	CurrentTime += DeltaTime;

	if (CurrentTime < FlightTime)
	{
		FVector NewPosition = StartLocation + InitialVelocity * CurrentTime + 0.5f * Gravity * CurrentTime * CurrentTime;
		SetActorLocation(NewPosition, true);
		//FHitResult HitResult;
		//// Sweep을 통해 충돌 감지
		//SetActorLocation(NewPosition, true, &HitResult);
		//if (HitResult.bBlockingHit)
		//{
		//	// 충돌 발생 시 OnHit 호출
		//	OnHit(HitResult.Component.Get(), HitResult.GetActor(), HitResult.GetComponent(), FVector::ZeroVector, HitResult);
		//	bHasHit = true;
		//	// OnHit 내에서 영역 생성 후 Destroy()를 호출하거나 여기서 Destroy()할 수 있음.
		//	return;
		//}
	}
	else // FlightTime 만료 시, 아직 충돌이 없으면
	{
		//SpawnDamageArea();
		//Destroy();
	}
}

void AWTProjectileSig::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AWTProjectileSig, TargetLocation);
	DOREPLIFETIME(AWTProjectileSig, bSpawnArea);
}

void AWTProjectileSig::SpawnDamageArea()
{
	bSpawnArea = false;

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
	AWTSkillArea* DamageArea = GetWorld()->SpawnActor<AWTSkillArea>(AWTSkillArea::StaticClass(), SpawnLocation, SpawnRotation, SpawnParams);
	if (DamageArea)
	{
		TArray<TSubclassOf<UWTSkillStatusEffect>> NewEffects;
		NewEffects.Add(UWTSigAttackEffect::StaticClass());
		DamageArea->SetSkillEffectClasses(NewEffects);

		// 영역 초기화: 반지름 300, 지속시간 3초, 효과 타입 "DoT"
		DamageArea->InitializeSkillArea(GetOwner(), StaticCachedBaseMaterial, 300.f, 3.f, FName("DoT"));
	}
}

void AWTProjectileSig::OnHitSig(UPrimitiveComponent* HitComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (bHasHit) return;
	bHasHit = true;
	UE_LOG(LogTemp, Log, TEXT("OnHitSig"));
	if (GetNetMode() == ENetMode::NM_DedicatedServer)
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
			if (UWTCharacterStatComponent* StatComp = OtherActor->FindComponentByClass<UWTCharacterStatComponent>())
			{
				StatComp->ApplyDamage(ProjDamage);
			}
			SpawnDamageArea();
			bSpawnArea = true;

			FTimerHandle DestroyTimerHandle;

			GetWorldTimerManager().SetTimer(DestroyTimerHandle, FTimerDelegate::CreateLambda([&]
			{
				Destroy();
			}), 0.1f, false);
			// 네트워크 레이턴시 고려해서 0.1 초 후에 서버에서 destroy 실행.
		}
	}
}

void AWTProjectileSig::SetTargetLocation(FVector InVector)
{	// 타겟 위치 설정 함수. 서버에서 동기화함.
	TargetLocation = InVector;
	UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("SetTargetLocation"));
}

void AWTProjectileSig::OnRep_SpawnArea()
{
	UE_LOG(LogTemp, Log, TEXT("OnRep_SpawnArea"));
	SpawnDamageArea();
}
