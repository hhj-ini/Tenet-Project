// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorIndicator/WTSkillRangeIndicator.h"
#include "Components/DecalComponent.h"
#include "Kismet/GameplayStatics.h"


AWTSkillRangeIndicator::AWTSkillRangeIndicator()
{
	PrimaryActorTick.bCanEverTick = true;

	RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootSceneComponent;

	CircleDecalComponent = CreateDefaultSubobject<UDecalComponent>(TEXT("Circle Decal Component"));
	CircleDecalComponent->SetupAttachment(RootComponent);
	CircleDecalComponent->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
	CircleDecalComponent->SetVisibility(false);
	CircleDecalComponent->SetHiddenInGame(false);
	CircleDecalComponent->DecalSize = FVector(50.f, 200.f, 200.f);

	RangeDecalComponent = CreateDefaultSubobject<UDecalComponent>(TEXT("Range Decal Component"));
	RangeDecalComponent->SetupAttachment(RootComponent);
	RangeDecalComponent->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));
	RangeDecalComponent->SetVisibility(false);
	RangeDecalComponent->SetHiddenInGame(false);
	RangeDecalComponent->DecalSize = FVector(50.f, 300.f, 300.f);
	
	static ConstructorHelpers::FObjectFinder<UMaterialInstance> CircleDecalMaterial(TEXT("/Game/WTIIN/MaterialLibrary/MI_ShowSkillRangeDecal"));
	if (CircleDecalMaterial.Succeeded())
	{
		CircleDecalComponent->SetDecalMaterial(CircleDecalMaterial.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInstance> RangeDecalMaterial(TEXT("/Game/WTIIN/MaterialLibrary/MI_ShowSkillMaxRangeDecal"));
	if (RangeDecalMaterial.Succeeded())
	{
		RangeDecalComponent->SetDecalMaterial(RangeDecalMaterial.Object);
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
	RangeDecalComponent->SetWorldLocation(PawnLoc);

	// 저장된 오프셋만큼 따라다니도록
	SetActorLocation(PawnLoc + DragOffset);
}

void AWTSkillRangeIndicator::InitSkillRange(float Range, float Radius)
{
	SkillRange = Range;
	SkillSize = Radius;
	CircleDecalComponent->DecalSize = FVector(100.f, SkillSize, SkillSize);
	RangeDecalComponent->DecalSize = FVector(100.f, SkillRange, SkillRange);

	UE_LOG(LogTemp, Warning, TEXT("SkillRange: %f"), SkillRange);
	UE_LOG(LogTemp, Warning, TEXT("SkillRadius: %f"), SkillSize);
	UE_LOG(LogTemp, Warning, TEXT("DecalSize: %f"), CircleDecalComponent->DecalSize.Y);
}

void AWTSkillRangeIndicator::ShowSkillRange()
{
	bIsActivated = true;

	CircleDecalComponent->SetVisibility(true);
	RangeDecalComponent->SetVisibility(true);
}

void AWTSkillRangeIndicator::HideSkillRange()
{
	bIsActivated = false;

	CircleDecalComponent->SetVisibility(false);
	RangeDecalComponent->SetVisibility(false);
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
