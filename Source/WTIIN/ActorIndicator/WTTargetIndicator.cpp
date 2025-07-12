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
		"MaterialInstanceConstant'/Game/WTIIN/MaterialLibrary/MI_AttackIndicator.MI_AttackIndicator'"));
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

    if (!bIsActivated) return;

    APlayerController* PC = Cast<APlayerController>(GetOwner());
    if (!PC || !PC->GetPawn()) return;
    APawn* Pawn = PC->GetPawn();

    // 캐릭터 현재 위치
    FVector PawnLoc = Pawn->GetActorLocation();
    PawnLoc.Z = 0.f;

    // 저장된 오프셋만큼 유지
    SetActorLocation(PawnLoc + DragOffset);
}

void AWTTargetIndicator::UpdateLocation(const FVector& NewLocation)
{
	// 1) 캐릭터(또는 플레이어 폰) 가져오기
	APlayerController* PC = Cast<APlayerController>(GetOwner());
	if (!PC || !PC->GetPawn()) return;

	APawn* Pawn = PC->GetPawn();

	// 2) 캐릭터 위치 기준으로 Z 0
	FVector PawnLoc = Pawn->GetActorLocation();
	PawnLoc.Z = 0.f;

	// 3) NewLocation은 바닥 히트 위치(라인트레이스 결과)라고 가정
	FVector TargetLoc = NewLocation;
	TargetLoc.Z = 0.f;

	// 4) 캐릭터로부터의 오프셋 계산
	FVector Dir = TargetLoc - PawnLoc;
	// (원거리 제한이 필요하다면 여기서 SkillRange 등으로 클램프)

	DragOffset = Dir;            // 저장
	bIsActivated = true;         // 활성화 플래그 설정

	// 5) 즉시 위치 반영
	SetActorLocation(PawnLoc + DragOffset);
}
