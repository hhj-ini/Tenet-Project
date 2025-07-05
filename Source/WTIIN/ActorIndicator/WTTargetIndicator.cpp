// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorIndicator/WTTargetIndicator.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceConstant.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
AWTTargetIndicator::AWTTargetIndicator()
{
	PrimaryActorTick.bCanEverTick = true;

	// // SphereComponent 생성 및 루트로 설정
	SphereComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SphereComponent"));
	RootComponent = SphereComponent;

	// 기본 Mesh로 Plane 사용 (원판 형태로 보이게 하려면 에디터에서 적절한 에셋을 지정하거나 Scale 조정)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		SphereComponent->SetStaticMesh(SphereMesh.Object);
		// 예: 구지름 30cm → 스케일 0.3
		SphereComponent->SetRelativeScale3D(FVector(0.3f));
		SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		SphereComponent->SetRelativeRotation(FRotator(90.f, 0.f, 0.f));
	}

	// DiscComponent 생성 (Cylinder 메시를 얇게 눕혀서 원판으로 사용)
	DiscComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DiscComponent"));
	DiscComponent->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> DiscMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (DiscMesh.Succeeded())
	{
		DiscComponent->SetStaticMesh(DiscMesh.Object);
		// 기본 Cylinder 반지름 약 50cm → 150cm 목표 → 스케일XY = 150/50 = 3
		// 두께는 거의 0에 가깝게 (0.01f)
		DiscComponent->SetRelativeScale3D(FVector(9.f, 9.f, 0.01f));
		DiscComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		// Flat하여 바닥에 붙도록 회전
		DiscComponent->SetRelativeRotation(FRotator(90.f, 0.f, 0.f));
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInstanceConstant> MIndicator(TEXT(
		"MaterialInstanceConstant'/Game/WTIIN/Model/MI_AttackIndicator.MI_AttackIndicator'"));
	if (MIndicator.Succeeded())
	{
		SphereComponent->SetMaterial(0, MIndicator.Object);
		DiscComponent->SetMaterial(0, MIndicator.Object);
	}
}

void AWTTargetIndicator::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AWTTargetIndicator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWTTargetIndicator::UpdateLocation(const FVector& NewLocation)
{
	// 시작점은 NewLocation 위쪽(예: 100 유닛 위)에서 시작
	FVector TraceStart = NewLocation + FVector(0.f, 0.f, 100.f);
	// 끝점은 NewLocation 아래쪽(예: 1000 유닛 아래)까지
	FVector TraceEnd = NewLocation - FVector(0.f, 0.f, 1000.f);

	FHitResult HitResult;
	FCollisionQueryParams TraceParams;
	TraceParams.AddIgnoredActor(this); // 자기 자신은 무시

	// 바닥(ECC_Visibility 또는 적절한 채널 사용)과 충돌 검사
	if (GetWorld()->LineTraceSingleByChannel(HitResult, TraceStart, TraceEnd, ECC_Visibility, TraceParams))
	{
		// 라인트레이스가 바닥에 닿으면 그 위치로 설정합니다.
		SetActorLocation(HitResult.Location);
	}
	else
	{
		// 라인트레이스 실패 시 기본적으로 Z=0 (예: 바닥)으로 설정
		FVector AdjustedLocation = NewLocation;
		AdjustedLocation.Z = 0.f;
		SetActorLocation(AdjustedLocation);
	}
}
