// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTProjectileSig.h"
#include "Player/WTPlayerController.h"
#include "ActorSkill/WTSkillArea.h"
#include "ActorSkill/WTSigAttackEffect.h" 

AWTProjectileSig::AWTProjectileSig()
{
	PrimaryActorTick.bCanEverTick = true;

	// 체공 시간
	FlightTime = 1.0f;

	// 중력 값 (Unreal 단위: cm/s²)
	Gravity = FVector(0.f, 0.f, -980.f);

	CurrentTime = 0.f;
}

void AWTProjectileSig::BeginPlay()
{
	Super::BeginPlay();

	// 발사체 생성 시점의 위치 저장
	StartLocation = GetActorLocation();

	// 소유자(발사한 플레이어)의 컨트롤러에서 최종 어택 인디케이터 위치를 가져옵니다.
	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (OwnerPawn)
	{
		if (APlayerController* PC = Cast<APlayerController>(OwnerPawn->GetController()))
		{
			if (AWTPlayerController* MyPC = Cast<AWTPlayerController>(PC))
			{
				TargetLocation = MyPC->GetFinalAttackIndicatorLocation();
			}
		}
	}

	// 초기 속도 계산식
	InitialVelocity = (TargetLocation - StartLocation - 0.5f * Gravity * FlightTime * FlightTime) / FlightTime;
	CurrentTime = 0.f;
}

void AWTProjectileSig::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bHasHit) return; // 이미 충돌한 경우 더 이상 처리하지 않음

	CurrentTime += DeltaTime;

	if (CurrentTime < FlightTime)
	{
		FVector NewPosition = StartLocation + InitialVelocity * CurrentTime + 0.5f * Gravity * CurrentTime * CurrentTime;
		FHitResult HitResult;

		// Sweep을 활성화하여 충돌 감지
		SetActorLocation(NewPosition, true, &HitResult);
		if (HitResult.bBlockingHit)
		{
			OnHit(HitResult.Component.Get(), HitResult.GetActor(), HitResult.GetComponent(), FVector::ZeroVector, HitResult);
			bHasHit = true;

			// 충돌 위치에 DoT 영역 생성
			SpawnDamageArea();
			Destroy();
		}
	}
	else
	{
		// FlightTime이 지나면 현재 위치에 DoT 영역 생성 후 파괴
		SpawnDamageArea();
		Destroy();
	}
}

void AWTProjectileSig::SpawnDamageArea()
{
	if (!HasAuthority())
	{
		return;
	}

	UMaterialInstance* BaseMaterial = LoadObject<UMaterialInstance>(
		nullptr, TEXT("/Game/WTIIN/MaterialLibrary/MI_SkillArea.MI_SkillArea")
	);

	if (!BaseMaterial)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to load material instance at runtime! Check asset path."));
		return;

	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	FVector SpawnLocation = GetActorLocation();
	FRotator SpawnRotation = FRotator::ZeroRotator;

	AWTSkillArea* DamageArea = GetWorld()->SpawnActor<AWTSkillArea>(AWTSkillArea::StaticClass(), SpawnLocation, SpawnRotation, SpawnParams);
	if (DamageArea)
	{
		TArray<TSubclassOf<UWTSkillStatusEffect>> NewEffects;
		NewEffects.Add(UWTSigAttackEffect::StaticClass());
		DamageArea->SetSkillEffectClasses(NewEffects);

		// 영역 초기화: 반지름 300, 지속시간 3초, 효과 타입 "DoT"
		DamageArea->InitializeSkillArea(GetOwner(), BaseMaterial, 300.f, 3.f, FName("DoT"));
	}
}