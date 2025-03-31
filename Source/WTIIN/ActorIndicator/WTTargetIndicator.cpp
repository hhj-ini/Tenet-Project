// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorIndicator/WTTargetIndicator.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
AWTTargetIndicator::AWTTargetIndicator()
{
	PrimaryActorTick.bCanEverTick = true;

	// MeshComponent 생성 및 루트로 설정
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;

	// 기본 Mesh로 Plane 사용 (원판 형태로 보이게 하려면 에디터에서 적절한 에셋을 지정하거나 Scale 조정)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (DefaultMesh.Succeeded())
	{
		MeshComponent->SetStaticMesh(DefaultMesh.Object);
		// 예: 투사체 크기와 동일하게 (예를 들어 30유닛) 스케일 설정
		MeshComponent->SetRelativeScale3D(FVector(0.3f));
	}

	// 충돌 비활성화
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 바닥에 붙게 하기 위해 피벗을 아래쪽으로 조정하거나, 회전을 적용 (여기서는 피벗 없이 회전)
	MeshComponent->SetRelativeRotation(FRotator(90.f, 0.f, 0.f));

}

void AWTTargetIndicator::BeginPlay()
{
	Super::BeginPlay();

	// 인디케이터 머티리얼이 지정되어 있다면 적용 (에디터에서 설정하거나 코드로 할당)
	if (IndicatorMaterial)
	{
		MeshComponent->SetMaterial(0, IndicatorMaterial);
	}
	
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
