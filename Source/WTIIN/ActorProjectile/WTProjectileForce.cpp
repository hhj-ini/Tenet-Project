// Fill out your copyright notice in the Description page of Project Settings.


#include "WTProjectileForce.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

#define FORCE_NAIAGARA TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile7.NS_Projectile7")
#define FORCE_NAIAGARA_HIT TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile_Hit7.NS_Projectile_Hit7")

AWTProjectileForce::AWTProjectileForce()
{
    // 고유 매쉬 지정 필요

    ProjectileSpeed = 600.0f; // 6 m/s

    ProjectileMesh->SetVisibility(false);

    // 컴포넌트 생성
    FireEffectComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FireEffect"));
    FireEffectComponent->SetupAttachment(RootComponent);
    FireEffectComponent->bAutoActivate = false;  // BeginPlay에서 활성화

    // 시스템 에셋 로드

    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagaraRef(FORCE_NAIAGARA);
    if (NiagaraRef.Succeeded())
    {
        FireEffectComponent->SetAsset(NiagaraRef.Object);
    }

    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> DeathEffectRef(FORCE_NAIAGARA_HIT);
    if (DeathEffectRef.Succeeded())
    {
        DeathEffect = DeathEffectRef.Object;
    }
}

void AWTProjectileForce::BeginPlay()
{
    Super::BeginPlay();

    // 이벤트 트리거—스폰 직후 이펙트 재생
    if (FireEffectComponent && FireEffectComponent->GetAsset())
    {
        FireEffectComponent->Activate(true);
    }
}

void AWTProjectileForce::Destroyed()
{
    Super::Destroyed();

    // 파괴 직전에 이펙트 스폰
    if (DeathEffect)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(),
            DeathEffect,
            GetActorLocation(),
            GetActorRotation()
        );
    }
}