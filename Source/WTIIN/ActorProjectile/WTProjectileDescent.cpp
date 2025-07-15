// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTProjectileDescent.h"
#include "Kismet/KismetMathLibrary.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

#define DESCENT_NIAGARA TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile12.NS_Projectile12")
#define DESCENT_NIAGARA_HIT TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile_Hit12.NS_Projectile_Hit12")

AWTProjectileDescent::AWTProjectileDescent()
{
    ProjectileSpeed = 700.f;

    InitialForwardVector = FVector::ZeroVector;

    ProjectileMesh->SetVisibility(false);

    // 컴포넌트 생성
    FireEffectComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FireEffect"));
    FireEffectComponent->SetupAttachment(RootComponent);
    FireEffectComponent->bAutoActivate = false;  // BeginPlay에서 활성화

    // 시스템 에셋 로드
    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagaraRef(DESCENT_NIAGARA);
    if (NiagaraRef.Succeeded())
    {
        FireEffectComponent->SetAsset(NiagaraRef.Object);
    }

    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> HitEffectRef(DESCENT_NIAGARA_HIT);
    if (HitEffectRef.Succeeded())
    {
        HitEffect = HitEffectRef.Object;
    }
}

void AWTProjectileDescent::BeginPlay()
{
    Super::BeginPlay();
    InitialForwardVector = GetActorForwardVector();

    // 이벤트 트리거—스폰 직후 이펙트 재생
    if (FireEffectComponent && FireEffectComponent->GetAsset())
    {
        FireEffectComponent->Activate(true);
    }

    InitialVelocity = FVector(InitialForwardVector.X, InitialForwardVector.Y, 0.f) * ProjectileSpeed;
    InitialLocation = GetActorLocation();
}

void AWTProjectileDescent::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 매 프레임 실제 이동한 거리(현재 속도 반영)를 누적
    AccumulatedDistance += ProjectileSpeed * DeltaTime;

    // 8m(800cm)를 기준으로 정규화된 변수 u (0 ~ 1)
    float u = AccumulatedDistance / 800.0f;
    u = FMath::Clamp(u, 0.0f, 1.0f);

    // 초기 전방 벡터 방향으로 선형 이동
    FVector LinearOffset = InitialForwardVector * AccumulatedDistance;

    // 옆(측면) 이동 방향: 초기 전방 벡터에 수직인 오른쪽 방향
    FVector SideDirection = FVector(-InitialForwardVector.Y, InitialForwardVector.X, 0.f).GetSafeNormal();

    // S자 형태의 옆 오프셋 계산: sin(2πu)는 u=0과 1에서 0, u=0.25에서 최대, u=0.75에서 최소 값을 가짐
    float LateralFactor = FMath::Sin(2 * PI * u);
    FVector LateralOffset = SideDirection * (CurveAmplitude * LateralFactor);

    // 최종 위치: 초기 위치에 전방 이동과 옆 오프셋을 합산
    FVector NewLocation = InitialLocation + LinearOffset + LateralOffset;
    SetActorLocation(NewLocation, true);

    CheckMovedDistance();
}

void AWTProjectileDescent::SpawnHitEffect()
{
    if (HitEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            this,
            HitEffect,
            GetActorLocation(),
            GetActorRotation()
        );
    }
}