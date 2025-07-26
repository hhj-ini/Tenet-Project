// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorIndicator/WTSkillRangeIndicator.h"
#include "Components/DecalComponent.h"
#include "Kismet/GameplayStatics.h"


AWTSkillRangeIndicator::AWTSkillRangeIndicator()
{
	PrimaryActorTick.bCanEverTick = true;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootSceneComponent;

	CircleMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Circle Mesh"));
	CircleMeshComponent->SetupAttachment(RootComponent);
	CircleMeshComponent->SetRelativeRotation(FRotator(0.f, 0.f, 0.f));
	CircleMeshComponent->SetVisibility(false);
	CircleMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	RangeMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Range Mesh"));
	RangeMeshComponent->SetupAttachment(RootComponent);
	RangeMeshComponent->SetRelativeRotation(FRotator(0.f, 0.f, 0.f));
	RangeMeshComponent->SetVisibility(false);
	RangeMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Mesh 로드
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		CircleMeshComponent->SetStaticMesh(CylinderMesh.Object);
		RangeMeshComponent->SetStaticMesh(CylinderMesh.Object);
	}

	// 머티리얼 로드
	static ConstructorHelpers::FObjectFinder<UMaterialInstance> CircleMat(TEXT("/Game/WTIIN/MaterialLibrary/MI_ShowSkillRangeDecal"));
	if (CircleMat.Succeeded())
	{
		CircleMeshComponent->SetMaterial(0, CircleMat.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInstance> RangeMat(TEXT("/Game/WTIIN/MaterialLibrary/MI_ShowSkillMaxRangeDecal"));
	if (RangeMat.Succeeded())
	{
		RangeMeshComponent->SetMaterial(0, RangeMat.Object);
	}
}

void AWTSkillRangeIndicator::BeginPlay()
{
	Super::BeginPlay();
}

void AWTSkillRangeIndicator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsActivated) return;

	APawn* Pawn = Cast<APlayerController>(GetOwner())->GetPawn();
	if (!Pawn) return;

	// 캐릭터 중심에 최대 사거리 링 갱신
	FVector PawnLoc = Pawn->GetActorLocation();
	PawnLoc.Z = 0.f;
	RangeMeshComponent->SetWorldLocation(PawnLoc);

	// 저장된 오프셋만큼 따라다니도록
	SetActorLocation(PawnLoc + DragOffset);
}

void AWTSkillRangeIndicator::InitSkillRange(float Range, float Radius)
{
	SkillRange = Range;
	SkillSize = Radius;

	float ScaleFactorRange = SkillRange / 50.f;  // 50은 기본 Cylinder 반경
	float ScaleFactorCircle = SkillSize / 50.f;

	RangeMeshComponent->SetWorldScale3D(FVector(ScaleFactorRange, ScaleFactorRange, 1.f));
	CircleMeshComponent->SetWorldScale3D(FVector(ScaleFactorCircle, ScaleFactorCircle, 1.f));
}

void AWTSkillRangeIndicator::ShowSkillRange()
{
	bIsActivated = true;

	CircleMeshComponent->SetVisibility(true);
	RangeMeshComponent->SetVisibility(true);
}

void AWTSkillRangeIndicator::HideSkillRange()
{
	bIsActivated = false;

	CircleMeshComponent->SetVisibility(false);
	RangeMeshComponent->SetVisibility(false);
}

void AWTSkillRangeIndicator::SetIndicatorLocation(const FVector& NewLocation)
{
	// 캐릭터 위치 가져오고 Z를 0으로 설정
	APawn * Pawn = Cast<APlayerController>(GetOwner())->GetPawn();
	if (!Pawn) return;
	FVector PawnLoc = Pawn->GetActorLocation();
	PawnLoc.Z = 0.f;
	
	// 캐릭터 중심 기준 offset 계산 & SkillRange 클램프
	FVector Dir = NewLocation - PawnLoc;
	Dir.Z = 0.f;
	if (Dir.Size() > SkillRange) {
		Dir = Dir.GetSafeNormal() * SkillRange;
	}
	
	// 캐릭터 기준 오프셋으로 저장
	DragOffset = Dir;

	// 즉시 위치 반영
	SetActorLocation(PawnLoc + DragOffset);
}

float AWTSkillRangeIndicator::GetSkillRange()
{
	return SkillRange;
}

FVector AWTSkillRangeIndicator::GetMouseLocation()
{
	return MouseLocation;
}
