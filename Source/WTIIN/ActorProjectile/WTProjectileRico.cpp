// Fill out your copyright notice in the Description page of Project Settings.


#include "WTProjectileRico.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

#define FIRE_SYSTEM_PATH_RICO TEXT("/Game/WTIIN/StylizedProjectileVFX_Pack/Effects/Fire/NS_Projectile_Fire.NS_Projectile_Fire")

AWTProjectileRico::AWTProjectileRico()
{
    // 속도 설정
    ProjectileSpeed = 500.0f; // 5 m/s
    
    ProjectileMesh->SetVisibility(false);

    // 컴포넌트 생성
    FireEffectComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FireEffect"));
    FireEffectComponent->SetupAttachment(RootComponent);
    FireEffectComponent->bAutoActivate = false;  // BeginPlay에서 활성화

    // 시스템 에셋 로드
    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> FireSys(FIRE_SYSTEM_PATH_RICO);
    if (FireSys.Succeeded())
    {
        FireEffectComponent->SetAsset(FireSys.Object);
    }
}

void AWTProjectileRico::BeginPlay()
{
    Super::BeginPlay();

    // 이벤트 트리거—스폰 직후 이펙트 재생
    if (FireEffectComponent && FireEffectComponent->GetAsset())
    {
        FireEffectComponent->Activate(true);
    }
}