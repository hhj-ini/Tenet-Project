// Fill out your copyright notice in the Description page of Project Settings.


#include "WTAttackIndicator.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceConstant.h"
#include "Components/CapsuleComponent.h"
#include "Character/WTCharacterBase.h"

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
    static ConstructorHelpers::FObjectFinder<UMaterialInstanceConstant> MIndicator(TEXT("/Game/WTIIN/MaterialLibrary/MI_RicoSkillIndicator.MI_RicoSkillIndicator"));
    if (MIndicator.Succeeded())
    {
        UE_LOG(LogTemp, Log, TEXT("Meterial OK"));
        PlaneMesh->SetMaterial(0, MIndicator.Object);
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInstanceConstant> SIndicator(TEXT("/Game/WTIIN/MaterialLibrary/MI_AttackIndicator.MI_AttackIndicator"));
    if (SIndicator.Succeeded())
    {
        UE_LOG(LogTemp, Log, TEXT("Meterial OK"));
        SectorMesh->SetMaterial(0, SIndicator.Object);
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
                        - FVector(0.f ,0.f ,OwningCharacter->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
        SetActorLocation(NewBase);
    }
}

void AWTAttackIndicator::InitIndicator(const FWTIndicatorSpec& Spec,
    AWTCharacterBase* InOwner,
    EWTIndicatorPurpose InPurpose)
{
    CurrentSpec = Spec;
    CurrentPurpose = InPurpose;
    OwningCharacter = InOwner;

    IndicatorShape = Spec.Shape;

    if (IndicatorShape == EIndicatorShape::Rectangle)
    {
        PlaneMesh->SetVisibility(true);
        SectorMesh->SetVisibility(false);

        // Plane 기본 100x100cm 기준
        float ScaleX = Spec.Width / 100.f;
        float ScaleY = Spec.Depth / 100.f;
        PlaneMesh->SetRelativeScale3D(FVector(ScaleX, ScaleY, 1.f));

        // 캐릭터 앞 오프셋
        const float StartOffsetCM = OwningCharacter->GetAttackIndicatorStartOffset(); // 기존 로직 그대로
        const float HalfDepth = Spec.Depth * 0.5f;
        PlaneMesh->SetRelativeLocation(FVector(0.f, StartOffsetCM + HalfDepth, 0.f));
    }
    else
    {
        PlaneMesh->SetVisibility(false);
        SectorMesh->SetVisibility(true);

        // 부채꼴 메시 스케일/머티리얼 파라미터 세팅 시 (지금은 매쉬 사용해서 세팅X)
    }
}

void AWTAttackIndicator::UpdateIndicator(const FVector& OwnerLoc, float YawDeg)
{
    SetActorLocation(OwnerLoc);
    SetActorRotation(FRotator(0, YawDeg, 0));
}
