// Fill out your copyright notice in the Description page of Project Settings.


#include "ActorProjectile/WTRicoSkillProjectile.h"
#include "Physics/WTCollision.h"
#include "Actor/WTBreakableBlockActor.h"
#include "Character/WTCharacterBase.h"
#include "CharacterStat/WTRewindComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

#define RICO_SKILL_NIAGARA TEXT("/Game/WTIIN/StylizedProjectileVFX_Pack/Effects/Arcade/NS_Projectile_Arcade.NS_Projectile_Arcade")
#define RICO_SKILL_NIAGARA_HIT TEXT("/Game/WTIIN/CartoonProjectileVFX/Niagara/NS_Projectile_Hit7.NS_Projectile_Hit7")


AWTRicoSkillProjectile::AWTRicoSkillProjectile()
{
	ProjectileSpeed = 700.0f; // 7 m/s

	if (ProjectileSphere)
	{
		ProjectileSphere->OnComponentHit.RemoveDynamic(this, &AWTProjectile::OnHit);
		ProjectileSphere->OnComponentHit.AddDynamic(this, &AWTRicoSkillProjectile::OnHitRico);
	}

	ProjectileMesh->SetVisibility(false);

	// 컴포넌트 생성
	FireEffectComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FireEffect"));
	FireEffectComponent->SetupAttachment(RootComponent);
	FireEffectComponent->bAutoActivate = false;  // BeginPlay에서 활성화

	// 시스템 에셋 로드
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagaraRef(RICO_SKILL_NIAGARA);
	if (NiagaraRef.Succeeded())
	{
		FireEffectComponent->SetAsset(NiagaraRef.Object);
	}

	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> HitEffectRef(RICO_SKILL_NIAGARA_HIT);
	if (HitEffectRef.Succeeded())
	{
		HitEffect = HitEffectRef.Object;
	}
}

void AWTRicoSkillProjectile::BeginPlay()
{
	Super::BeginPlay();

	// 이벤트 트리거—스폰 직후 이펙트 재생
	if (FireEffectComponent && FireEffectComponent->GetAsset())
	{
		FireEffectComponent->Activate(true);
	}
}

void AWTRicoSkillProjectile::OnHitRico(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    if (bHasHit)
    {
        return;
    }
    bHasHit = true;

    UE_LOG(LogTemp, Log, TEXT("OnHit RicoSkillProjectile"));

	SpawnHitEffect();

	if (GetNetMode() != ENetMode::NM_Client)
	{
		AActor* MyOwner = GetOwner();
		UE_LOG(LogTemp, Warning, TEXT("OnHit Authority: %s"), HasAuthority() ? TEXT("Server") : TEXT("Client"));

		if (MyOwner)
		{
			UE_LOG(LogTemp, Warning, TEXT("OnHit: Projectile Owner: %s, Hit Actor: %s"), *MyOwner->GetName(), *OtherActor->GetName());
		}

		// 충돌한 대상이 유효하고, 발사체 자신 및 소유자가 아니라면
		if (OtherActor && OtherActor != this && OtherActor != MyOwner)
		{
			UE_LOG(LogTemp, Warning, TEXT("ReWind Rogic Call"));

			// 시전자(발사체 소유자) 리와인드 호출
			if (AWTCharacterBase* OwnerCharacter = Cast<AWTCharacterBase>(GetOwner()))
			{
				if (UWTRewindComponent* RewindComp = OwnerCharacter->FindComponentByClass<UWTRewindComponent>())
				{
					// 시전자이므로 Energy를 강제로 0으로 유지
					RewindComp->SetForceZeroEnergy(true);

					float QueryTime = GetWorld()->GetTimeSeconds() - 3.f;
					FWTRewindState Snapshot = RewindComp->GetSnapshotAtTime(QueryTime);
					// 여기서 Snapshot은 그대로 사용 (이미 시전자 모드가 켜짐)
					IWTRewindableInterface::Execute_RewindToState(OwnerCharacter, Snapshot);
				}
			}

			// 피격자 리와인드 호출 (에너지 변경 없이 원본 스냅샷 사용)
			if (OtherActor && OtherActor->GetClass()->ImplementsInterface(UWTRewindableInterface::StaticClass()))
			{
				if (UWTRewindComponent* OtherRewindComp = OtherActor->FindComponentByClass<UWTRewindComponent>())
				{
					// 피격자는 시전자 모드가 아닌 상태여야 하므로 강제하지 않음 (기본 false)
					OtherRewindComp->SetForceZeroEnergy(false);

					float RewindTime = GetWorld()->GetTimeSeconds() - 3.f;
					FWTRewindState Snapshot = OtherRewindComp->GetSnapshotAtTime(RewindTime);
					IWTRewindableInterface::Execute_RewindToState(OtherActor, Snapshot);
				}
			}

			FTimerHandle DestroyTimerHandle;
			GetWorldTimerManager().SetTimer(DestroyTimerHandle, FTimerDelegate::CreateLambda([&] {
				Destroy();
				}), 0.1f, false);
			// 네트워크 레이턴시 고려해서 0.1 초 후에 서버에서 destroy 실행.
		}
	}   
}


void AWTRicoSkillProjectile::SpawnHitEffect()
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

EWTSkillType AWTRicoSkillProjectile::GetSkillType()
{
	return EWTSkillType::RicoSkill;
}