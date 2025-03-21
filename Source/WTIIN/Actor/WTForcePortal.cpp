// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTForcePortal.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AWTForcePortal::AWTForcePortal()
{
    PrimaryActorTick.bCanEverTick = false;

    // 1. Static Mesh Component 생성 및 루트 컴포넌트로 설정
    PortalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortalMesh"));
    RootComponent = PortalMesh;

    // 2. 디버깅용으로 기본 큐브 메쉬 로드 (/Engine/BasicShapes/Cube)
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded())
    {
        PortalMesh->SetStaticMesh(CubeMesh.Object);
        // 기본 큐브(100cm)를 0.5 스케일로 변경하여 50cm(0.5m) 크기로 만듦
        PortalMesh->SetWorldScale3D(FVector(0.5f));
    }

    // 3. 메쉬의 피벗은 중앙에 있으므로, 바닥이 액터 원점에 오도록 Z축으로 25cm 올림 (50cm의 절반)
    PortalMesh->SetRelativeLocation(FVector(0.f, 0.f, 25.f));

    // 4. 포탈의 피해 관련 변수 초기화
    DamageCount = 0;
    MaxDamage = 4;
}

// Called when the game starts or when spawned
void AWTForcePortal::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWTForcePortal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

