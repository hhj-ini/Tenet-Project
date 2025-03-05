// Fill out your copyright notice in the Description page of Project Settings.


#include "WTCharacterSley.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"
#include "Engine/DamageEvents.h"
#include "DrawDebugHelpers.h"

AWTCharacterSley::AWTCharacterSley()
{
	// 캐릭터 스텟 지정
	SelectedCharacter = FName("Sley");
	bEnableComboAttack = false;
}

void AWTCharacterSley::BeginPlay()
{
    Super::BeginPlay();
}

void AWTCharacterSley::MeleeAttackHitCheck()
{
    if (HasAuthority())
    {
        // 공격 파라미터: 반지름 300cm(3m), 전체 50도 (양쪽 25도씩)
        const float AttackRadius = 300.f;
        const float TotalConeAngle = 50.f;
        const float HalfConeAngle = TotalConeAngle / 2.f;
        const float CosThreshold = FMath::Cos(FMath::DegreesToRadians(HalfConeAngle));

        const FVector MyLocation = GetActorLocation();
        const FVector Forward = GetActorForwardVector();

        // FHitResult를 사용하여 Overlap 테스트와 유사한 결과를 얻습니다.
        TArray<FHitResult> HitResults;
        FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SleyAttack), false, this);

        bool bHit = GetWorld()->SweepMultiByChannel(
            HitResults,
            MyLocation,
            MyLocation, // 시작과 끝을 동일하게 하여 정적 오버랩 검사처럼 사용
            FQuat::Identity,
            ECC_Pawn,    // Pawn 충돌 채널 (필요시 적절한 채널로 수정)
            FCollisionShape::MakeSphere(AttackRadius),
            QueryParams
        );
        
        const float AttackDamage = Stat->GetTotalStat().AttackDamage;

        // 각 Hit 결과에 대해 슬리의 전방 50도 범위 내에 있는지 체크 후 데미지 적용
        for (auto& Hit : HitResults)
        {
            AActor* OtherActor = Hit.GetActor();
            if (OtherActor)
            {
                FVector ToOther = (OtherActor->GetActorLocation() - MyLocation).GetSafeNormal();
                float Dot = FVector::DotProduct(Forward, ToOther);
                if (Dot >= CosThreshold)
                {
                    FDamageEvent DamageEvent;
                    OtherActor->TakeDamage(AttackDamage, DamageEvent, GetController(), this);
                }
            }
        }

        for (auto& Hit : HitResults)
        {
            AActor* OtherActor = Hit.GetActor();
            if (OtherActor && OtherActor != this)
            {
                // APawn 타입이 아닌 액터는 무시 (플레이어만 대상으로 가정)
                if (!OtherActor->IsA(APawn::StaticClass()))
                {
                    continue;
                }

                FVector ToOther = (OtherActor->GetActorLocation() - MyLocation).GetSafeNormal();
                float Dot = FVector::DotProduct(Forward, ToOther);
                if (Dot >= CosThreshold)
                {
                    FDamageEvent DamageEvent;
                    OtherActor->TakeDamage(AttackDamage, DamageEvent, GetController(), this);
                }
            }
        }

#if ENABLE_DRAW_DEBUG
        bool bValidPawnHit = false;
        for (const FHitResult& Hit : HitResults)
        {
            AActor* HitActor = Hit.GetActor();
            if (HitActor && HitActor->IsA(APawn::StaticClass()))
            {
                bValidPawnHit = true;
                break;
            }
        }
        FColor DrawColor = bValidPawnHit ? FColor::Green : FColor::Red;
        DrawDebugCone(GetWorld(), MyLocation, Forward, AttackRadius,
            FMath::DegreesToRadians(HalfConeAngle), FMath::DegreesToRadians(HalfConeAngle),
            12, DrawColor, false, 2.f);
#endif
    }
}