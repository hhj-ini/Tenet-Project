// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorIndicator/WTShowSkillRangeActor.h"
#include "Components/DecalComponent.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AWTShowSkillRangeActor::AWTShowSkillRangeActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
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

// Called when the game starts or when spawned
void AWTShowSkillRangeActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWTShowSkillRangeActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bIsActivated)
	{
		if (APlayerController* PC = Cast<APlayerController>(GetOwner()))
			if (APawn* Pawn = PC->GetPawn())
			{
				FVector Loc = Pawn->GetActorLocation();
				Loc.Z = 0.f;
				RangeDecalComponent->SetWorldLocation(Loc);
			}
	}
}

void AWTShowSkillRangeActor::InitSkillRange(float Range, float Radius)
{
	SkillRange = Range;
	SkillSize = Radius;
	CircleDecalComponent->DecalSize = FVector(100.f, SkillSize, SkillSize);
	RangeDecalComponent->DecalSize = FVector(100.f, SkillRange, SkillRange);
	UE_LOG(LogTemp, Warning, TEXT("SkillRange: %f"), SkillRange);
	UE_LOG(LogTemp, Warning, TEXT("SkillRadius: %f"), SkillSize);
	UE_LOG(LogTemp, Warning, TEXT("DecalSize: %f"), CircleDecalComponent->DecalSize.Y);
}

void AWTShowSkillRangeActor::ShowSkillRange()
{
	bIsActivated = true;
	CircleDecalComponent->SetVisibility(true);
	RangeDecalComponent->SetVisibility(true);
}

void AWTShowSkillRangeActor::HideSkillRange()
{
	bIsActivated = false;
	CircleDecalComponent->SetVisibility(false);
	RangeDecalComponent->SetVisibility(false);
}

void AWTShowSkillRangeActor::UpdateLocation()
{
	//// 스킬 범위 위치 업데이트
	//FVector CharacterLocation;

	//APlayerController* PC = Cast<APlayerController>(GetOwner());
	//if (PC)
	//{
	//	APawn* ControlledPawn = PC->GetPawn();
	//	if (ControlledPawn)
	//	{
	//		CharacterLocation = ControlledPawn->GetActorLocation();
	//	}
	//}

	//// 사거리 위치 업데이트
	//CharacterLocation.Z = 0.f;
	//RangeDecalComponent->SetWorldLocation(CharacterLocation);

	//// 디버그 구체로 디칼의 위치와 크기 확인
	//// DrawDebugSphere(GetWorld(), MouseLocation, SkillSize, 12, FColor::Green, false, -1.0f);
	//// UE_LOG(LogTemp, Warning, TEXT("New Location: %s"), *MouseLocation.ToString());
}

void AWTShowSkillRangeActor::SetIndicatorLocation(const FVector& NewLocation)
{
	// ② 캐릭터 위치 가져오기
	APawn * Pawn = Cast<APlayerController>(GetOwner())->GetPawn();
	if (!Pawn) return;
	
	FVector PawnLoc = Pawn->GetActorLocation();
	PawnLoc.Z = 0.f;
	
	// ③ 캐릭터 중심 기준 offset 계산 & SkillRange 클램프
	FVector Dir = NewLocation - PawnLoc;
	Dir.Z = 0.f;
	if (Dir.Size() > SkillRange)
		 Dir = Dir.GetSafeNormal() * SkillRange;
	
	// ④ 월드 위치로 decal 이동
	FVector CircleLoc = PawnLoc + Dir;
	SetActorLocation(CircleLoc);
}

float AWTShowSkillRangeActor::GetSkillRange()
{
	return SkillRange;
}

FVector AWTShowSkillRangeActor::GetMouseLocation()
{
	return MouseLocation;
}
