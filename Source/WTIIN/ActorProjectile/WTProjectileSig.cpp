// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTProjectileSig.h"
#include "Player/WTPlayerController.h"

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

	// 플레이어 컨트롤러에서 최종 어택 인디케이터 위치를 가져옴
	if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
	{
		if (AWTPlayerController* MyPC = Cast<AWTPlayerController>(PC))
		{
			// 아래와 같이 최종 어택 인디케이터 위치를 가져옵니다.
			TargetLocation = MyPC->GetFinalAttackIndicatorLocation();
		}
	}

	// 초기 속도 계산 식
	InitialVelocity = (TargetLocation - StartLocation - 0.5f * Gravity * FlightTime * FlightTime) / FlightTime;

	CurrentTime = 0.f;
}

void AWTProjectileSig::Tick(float DeltaTime)
{
	CurrentTime += DeltaTime;

	if (CurrentTime < FlightTime)
	{
		// 포물선 운동 공식에 따른 새 위치 계산
		FVector NewPosition = StartLocation + InitialVelocity * CurrentTime + 0.5f * Gravity * CurrentTime * CurrentTime;
		FHitResult HitResult;

		// Sweep을 활성화하여 충돌을 감지
		SetActorLocation(NewPosition, true, &HitResult);
		if (HitResult.bBlockingHit)
		{
			OnHit(HitResult.Component.Get(), HitResult.GetActor(), HitResult.GetComponent(), FVector::ZeroVector, HitResult);
		}

	}
	else
	{
		// 체공시간이 지났는데 낙하를 못했을 때
		Destroy();
	}
}