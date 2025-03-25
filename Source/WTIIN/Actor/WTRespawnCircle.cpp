// Fill out your copyright notice in the Description page of Project Settings.


#include "WTRespawnCircle.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Character/WTCharacterNonPlayer.h"
#include "Components/WidgetComponent.h"

AWTRespawnCircle::AWTRespawnCircle()
{

    SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
    RootComponent = SphereComponent;
    SphereComponent->InitSphereRadius(50.f);
    SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    UStaticMeshComponent* MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    MeshComp->SetupAttachment(RootComponent);
    MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (MeshAsset.Succeeded())
    {
        MeshComp->SetStaticMesh(MeshAsset.Object);
        MeshComp->SetRelativeLocation(FVector(0.f, 0.f, 10.f));
        MeshComp->SetRelativeScale3D(FVector(0.5f));
    }

    UMaterialInterface* MaterialInstance = LoadObject<UMaterialInstance>(
        nullptr, TEXT("/Game/WTIIN/MaterialLibrary/MI_SkillArea.MI_SkillArea")
    );

    if (MaterialInstance)
    {
        UMaterialInstanceDynamic* DynMat = UMaterialInstanceDynamic::Create(MaterialInstance, this);
        if (DynMat)
        {
        
            DynMat->SetScalarParameterValue(FName("Opacity"), 3.0f);
            DynMat->SetVectorParameterValue(FName("Areacolor"), FLinearColor(1.0f, 0.5f, 0.0f, 1.0f));
            // 동적 머티리얼을 메쉬에 적용
            if (MeshComp)
            {
                MeshComp->SetMaterial(0, DynMat);
            }
        }
    }

    bReplicates = true;
}

void AWTRespawnCircle::BeginPlay()
{
    Super::BeginPlay();
    // 10초 후 자동 소멸
    SetLifeSpan(5.f);
}

void AWTRespawnCircle::Destroyed()
{
    if (GetNetMode() == ENetMode::NM_Client)
    {
        AWTCharacterNonPlayer* OwnerCharacter = Cast<AWTCharacterNonPlayer>(GetOwner());

        // 이동 모드를 다시 걷기(Walking)로 전환
        OwnerCharacter->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);

        // 충돌 활성화
        OwnerCharacter->SetActorEnableCollision(true);

        // 숨겨진 액터를 다시 보이게 함 (필요 시)
        OwnerCharacter->SetActorHiddenInGame(false);

        // 위젯 다시 보이도록 설정
        if (OwnerCharacter->GetHpBar())
        {
            OwnerCharacter->GetHpBar()->SetHiddenInGame(false);
        }
        if (OwnerCharacter->GetEnergyBar())
        {
            OwnerCharacter->GetEnergyBar()->SetHiddenInGame(false);
        }

        // 현재 재생 중인 모든 몽타주를 중지하여 Idle 애니메이션으로 복귀
        if (OwnerCharacter->GetMesh() && OwnerCharacter->GetMesh()->GetAnimInstance())
        {
            OwnerCharacter->GetMesh()->GetAnimInstance()->StopAllMontages(0.f);
        }
    }
    Super::Destroyed();
    OnExpired.Broadcast();
}

