// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorIndicator/FootIndicatorComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Character/WTCharacterBase.h"
#include "GameFramework/Character.h"
#include "Components/CapsuleComponent.h"


UFootIndicatorComponent::UFootIndicatorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
    HeightOffset = 1.f;
    //SetIsReplicated(true);

    IndicatorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FootIndicatorMesh"));
    IndicatorMesh->SetupAttachment(this);
    IndicatorMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    IndicatorMesh->SetRelativeScale3D(FVector(1.5f, 1.5f, 1.5f));
    IndicatorMesh->SetCastShadow(false);
    IndicatorMesh->SetRelativeLocation(FVector(0, 0, HeightOffset));
    IndicatorMesh->SetVisibility(true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaneMeshObj(TEXT("/Engine/BasicShapes/Plane"));
    if (PlaneMeshObj.Succeeded())
    {
        IndicatorMesh->SetStaticMesh(PlaneMeshObj.Object);
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MatInst(TEXT("/Game/WTIIN/MaterialLibrary/MI_FootIndicator.MI_FootIndicator"));
    if (MatInst.Succeeded())
    {
        IndicatorMaterial = MatInst.Object;
        IndicatorMesh->SetMaterial(0, IndicatorMaterial);
    }

    SetUsingAbsoluteRotation(true);
    IndicatorMesh->SetUsingAbsoluteRotation(false);
}

void UFootIndicatorComponent::UpdateColor(const FLinearColor& NewColor)
{
    if (!IndicatorMaterial || !IndicatorMesh) return;

    if (!DynamicMatInst)
    {
        DynamicMatInst = UMaterialInstanceDynamic::Create(IndicatorMaterial, this);
    }

    if (DynamicMatInst)
    {
        DynamicMatInst->SetVectorParameterValue(FName("FootRingColor"), NewColor);
        IndicatorMesh->SetMaterial(0, DynamicMatInst);
    }
}

void UFootIndicatorComponent::BeginPlay()
{
	Super::BeginPlay();
}

void UFootIndicatorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    FVector CharLoc = GetOwner()->GetActorLocation();

    // Flat 지형이라면 단순 오프셋
    float HalfH = Cast<ACharacter>(GetOwner())->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    FVector GroundPos = FVector(CharLoc.X, CharLoc.Y, CharLoc.Z - HalfH + HeightOffset);

    // 월드 위치 덮어쓰기
    SetWorldLocation(GroundPos);

    // 누적 Yaw 에 속도 곱해서 회전값 갱신
    CurrentYaw += RotationSpeed * DeltaTime;
    // 360도 넘어갈 때 정리
    if (CurrentYaw > 360.f) CurrentYaw -= 360.f;

    IndicatorMesh->SetRelativeRotation(FRotator(0.f, CurrentYaw, 0.f));
}

void UFootIndicatorComponent::SetIndicatorVisibility(bool isVisible)
{
    if (IndicatorMesh)
    {
        IndicatorMesh->SetVisibility(isVisible);
    }
}

