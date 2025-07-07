// Fill out your copyright notice in the Description page of Project Settings.


#include "WTAttackIndicator.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceConstant.h"
#include "Components/CapsuleComponent.h"

AWTAttackIndicator::AWTAttackIndicator()
{
	PrimaryActorTick.bCanEverTick = true;

    USceneComponent* SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    RootComponent = SceneRoot;

    // PlaneMesh 세팅
    PlaneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaneMesh"));
    PlaneMesh->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneAsset(TEXT("/Engine/BasicShapes/Plane"));
    if (PlaneAsset.Succeeded())
    {
        PlaneMesh->SetStaticMesh(PlaneAsset.Object);
        PlaneMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        PlaneMesh->SetRelativeRotation(FRotator(0, 0, 0));
    }

    // SectorMesh 세팅 (부채꼴 메시를 할당)
    SectorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SectorMesh"));
    SectorMesh->SetupAttachment(RootComponent);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SectorAsset(TEXT("/Game/WTIIN/Model/Sley/SM_Sector.SM_Sector"));
    if (SectorAsset.Succeeded())
    {
        SectorMesh->SetStaticMesh(SectorAsset.Object);
        SectorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        SectorMesh->SetRelativeRotation(FRotator(0, 0, 180));
    }

    // 머터리얼 세팅
    static ConstructorHelpers::FObjectFinder<UMaterialInstanceConstant> MIndicator(TEXT(
        "MaterialInstanceConstant'/Game/WTIIN/MaterialLibrary/MI_AttackIndicator.MI_AttackIndicator'"));
    
    if (MIndicator.Succeeded())
    {
        UE_LOG(LogTemp, Log, TEXT("Meterial OK"));
        PlaneMesh->SetMaterial(0, MIndicator.Object);
        SectorMesh->SetMaterial(0, MIndicator.Object);
    }
}

void AWTAttackIndicator::BeginPlay()
{
    Super::BeginPlay();
}

void AWTAttackIndicator::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    // OwnerCharacter 위치가 바뀌면 항상 재배치
    if (OwningCharacter)
    {
        FVector NewBase = OwningCharacter->GetCapsuleComponent()->GetComponentLocation() 
                        - FVector(0,0,OwningCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
        SetActorLocation(NewBase);
    }
}

void AWTAttackIndicator::InitIndicator(EIndicatorShape Shape,
    float InRectW, float InRectD,
    float InInnerR, float InOuterR, float InAngle,
    AWTCharacterBase* InOwner)
{
    IndicatorShape = Shape;
    RectWidth = InRectW;
    RectDepth = InRectD;
    InnerRadius = InInnerR;
    OuterRadius = InOuterR;
    AngleDeg = InAngle;

    OwningCharacter = InOwner;

    if (IndicatorShape == EIndicatorShape::Rectangle)
    {
        PlaneMesh->SetVisibility(true);
        SectorMesh->SetVisibility(false);

        // Plane 기본 100×100cm 기준 스케일
        float ScaleX = RectWidth / 100.f;
        float ScaleY = RectDepth / 100.f;
        PlaneMesh->SetRelativeScale3D(FVector(ScaleX, ScaleY, 1.f));

        // 시작 오프셋(캐릭터 앞 몇 cm 지점)
        const float StartOffsetCM = OwningCharacter->GetAttackIndicatorStartOffset();

        const float HalfDepth = RectDepth * 0.5f;

        // 메시 위치: 시작 오프셋
        PlaneMesh->SetRelativeLocation(FVector(0.f, StartOffsetCM + HalfDepth, 0.f));
    }
    else // Sector 방식
    {
        PlaneMesh->SetVisibility(false);
        SectorMesh->SetVisibility(true);
    }
}

void AWTAttackIndicator::UpdateIndicator(const FVector& OwnerLoc, float YawDeg)
{
    SetActorLocation(OwnerLoc);
    SetActorRotation(FRotator(0, YawDeg, 0));
}
