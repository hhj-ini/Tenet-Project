// Fill out your copyright notice in the Description page of Project Settings.


#include "WTProjectileForce.h"

#define FIRE_SYSTEM_PATH_FORCE TEXT("/Game/WTIIN/StylizedProjectileVFX_Pack/Effects/Electric/NS_Projectile_Electric.NS_Projectile_Electric")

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
    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> FireSys(FIRE_SYSTEM_PATH_FORCE);
    if (FireSys.Succeeded())
    {
        FireEffectComponent->SetAsset(FireSys.Object);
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