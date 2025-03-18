// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTTargetIndigator.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
AWTTargetIndigator::AWTTargetIndigator()
{
	PrimaryActorTick.bCanEverTick = true;

	// MeshComponent 생성 및 루트로 설정
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;

	// 기본 Mesh로 Plane 사용 (원판 형태로 보이게 하려면 에디터에서 적절한 에셋을 지정하거나 Scale 조정)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMesh(TEXT("/Engine/BasicShapes/Plane.Plane"));
	if (PlaneMesh.Succeeded())
	{
		MeshComponent->SetStaticMesh(PlaneMesh.Object);
		// 예: 투사체 크기와 동일하게 (예를 들어 30유닛) 스케일 설정
		MeshComponent->SetWorldScale3D(FVector(0.3f, 0.3f, 0.3f));
	}

	// 충돌 비활성화
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 바닥에 붙게 하기 위해 피벗을 아래쪽으로 조정하거나, 회전을 적용 (여기서는 피벗 없이 회전)
	MeshComponent->SetRelativeRotation(FRotator(90.f, 0.f, 0.f));

}

void AWTTargetIndigator::BeginPlay()
{
	Super::BeginPlay();

	// 인디케이터 머티리얼이 지정되어 있다면 적용 (에디터에서 설정하거나 코드로 할당)
	if (IndicatorMaterial)
	{
		MeshComponent->SetMaterial(0, IndicatorMaterial);
	}
	
}

// Called every frame
void AWTTargetIndigator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWTTargetIndigator::UpdateLocation(const FVector& NewLocation)
{
	// 인디케이터가 항상 바닥(Z=0 또는 원하는 고정 높이)에 붙도록 Z값을 보정합니다.
	FVector UpdatedLocation = NewLocation;
	UpdatedLocation.Z = 0.0f;  // 여기서 0.0f 대신 실제 바닥 높이로 조정할 수 있음.
	SetActorLocation(UpdatedLocation);
}