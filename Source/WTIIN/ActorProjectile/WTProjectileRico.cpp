// Fill out your copyright notice in the Description page of Project Settings.


#include "WTProjectileRico.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

#define RICO_NIAGARA TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile11.NS_Projectile11")
#define RICO_NIAGARA_HIT TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile_Hit11.NS_Projectile_Hit11")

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
    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagaraRef(RICO_NIAGARA);
    if (NiagaraRef.Succeeded())
    {
        FireEffectComponent->SetAsset(NiagaraRef.Object);
    }

    static ConstructorHelpers::FObjectFinder<UNiagaraSystem> HitEffectRef(RICO_NIAGARA_HIT);
    if (HitEffectRef.Succeeded())
    {
        HitEffect = HitEffectRef.Object;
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

void AWTProjectileRico::SpawnHitEffect()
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