// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorIndicator/LookDirectionIndicatorComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "Character/WTCharacterBase.h"
#include "Components/CapsuleComponent.h"


ULookDirectionIndicatorComponent::ULookDirectionIndicatorComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    //SetIsReplicated(true);
    HeightOffset = 1.f;

    DirectionMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DirectionMesh"));
    DirectionMesh->SetupAttachment(this);
    DirectionMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    DirectionMesh->SetCastShadow(false);
    DirectionMesh->SetRelativeLocation(FVector(70, 0, HeightOffset));
    DirectionMesh->SetRelativeScale3D(FVector(0.5f, 0.5f, 0.5f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> TriangleMeshObj(TEXT("/Engine/BasicShapes/Plane"));
    if (TriangleMeshObj.Succeeded())
    {
        DirectionMesh->SetStaticMesh(TriangleMeshObj.Object);
    }

    static ConstructorHelpers::FObjectFinder<UMaterialInterface> MatInst(TEXT("/Game/WTIIN/MaterialLibrary/MI_ArrowIndicator.MI_ArrowIndicator"));
    if (MatInst.Succeeded())
    {
        IndicatorMaterial = MatInst.Object;
        DirectionMesh->SetMaterial(0, IndicatorMaterial);
    }
}

void ULookDirectionIndicatorComponent::UpdateColor(const FLinearColor& NewColor)
{
    if (!IndicatorMaterial || !DirectionMesh) return;

    if (!DynamicMatInst)
    {
        // 다이내믹 머티리얼 인스턴스를 처음 생성
        DynamicMatInst = UMaterialInstanceDynamic::Create(IndicatorMaterial, this);
    }

    if (DynamicMatInst)
    {
        DynamicMatInst->SetVectorParameterValue(FName("ArrowColor"), NewColor);
        DirectionMesh->SetMaterial(0, DynamicMatInst);
    }
}

void ULookDirectionIndicatorComponent::OnRegister()
{
    Super::OnRegister();
    if (AActor* Owner = GetOwner())
    {
        AttachToComponent(Owner->GetRootComponent(), FAttachmentTransformRules::KeepRelativeTransform);
    }
}

void ULookDirectionIndicatorComponent::BeginPlay()
{
    Super::BeginPlay();

    if (DirectionMesh && IndicatorMaterial)
    {
        DirectionMesh->SetMaterial(0, IndicatorMaterial);
    }

    DirectionMesh->SetRelativeRotation(FRotator(0.f, 90.f, 0.f));
}

void ULookDirectionIndicatorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
    if (AActor* Owner = GetOwner())
    {
        SetWorldRotation(Owner->GetActorRotation());
    }

    FVector CharLoc = GetOwner()->GetActorLocation();
    // Flat 지형이라면 단순 오프셋
    float HalfH = Cast<ACharacter>(GetOwner())->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    FVector GroundPos = FVector(CharLoc.X, CharLoc.Y, CharLoc.Z - HalfH + HeightOffset);

    // 월드 위치 덮어쓰기
    SetWorldLocation(GroundPos);
    // 회전은 Yaw 만
    FRotator R = GetOwner()->GetActorRotation();
    SetWorldRotation(FRotator(0.f, R.Yaw, 0.f));
}

