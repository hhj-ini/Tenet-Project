// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTForcePortal.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"

AWTForcePortal::AWTForcePortal()
{
	PrimaryActorTick.bCanEverTick = false;

	// 1. Static Mesh Component 생성 및 루트 컴포넌트로 설정
	PortalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortalMesh"));
	RootComponent = PortalMesh;

	// 2. 디버깅용 기본 큐브 메쉬 로드 (/Engine/BasicShapes/Cube)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		PortalMesh->SetStaticMesh(CubeMesh.Object);
		// 기본 큐브(100cm)를 0.5 스케일로 변경하여 50cm 크기로 만듦
		PortalMesh->SetWorldScale3D(FVector(0.5f));
	}

	// 3. 포탈 메쉬의 충돌을 비활성화하여 물리적 충돌(밟힘, 막힘 등)이 발생하지 않도록 함
	PortalMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PortalMesh->SetCollisionResponseToAllChannels(ECR_Ignore);

	// 4. 메쉬 피벗이 중앙에 있으므로, 바닥(하단)이 액터 원점과 일치하도록 Z축으로 25cm 올림
	PortalMesh->SetRelativeLocation(FVector(0.f, 0.f, 25.f));

	// 5. 포탈 피해 관련 변수 초기화
	DamageCount = 0;
	MaxDamage = 4;
}

void AWTForcePortal::BeginPlay()
{
	Super::BeginPlay();

	// 바닥에 부착되도록 현재 위치에서 아래로 라인 트레이스를 수행합니다.
	FVector Start = GetActorLocation();
	FVector End = Start - FVector(0.f, 0.f, 1000.f); // 충분히 아래로 내려감
	FHitResult HitResult;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, Params))
	{
		// 포탈 메쉬의 하단(50cm 높이의 절반, 25cm 아래)이 바닥에 닿도록 위치 조정
		FVector NewLocation = HitResult.Location + FVector(0.f, 0.f, 25.f);
		SetActorLocation(NewLocation);
	}

	// (옵션) 디버그용 라인 표시
	// DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, 5.f, 0, 2.f);
}

void AWTForcePortal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
