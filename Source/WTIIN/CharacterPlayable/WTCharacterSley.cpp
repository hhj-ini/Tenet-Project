#include "WTCharacterSley.h"
#include "Engine/EngineTypes.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"
#include "Engine/DamageEvents.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DrawDebugHelpers.h"
#include "TimerManager.h"
#include "GameFramework/Character.h" // ACharacter 사용을 위해

AWTCharacterSley::AWTCharacterSley()
{
    // 캐릭터 스텟 지정
    SelectedCharacter = FName("Sley");
    bEnableComboAttack = false;

    // 기본 돌진 값 설정 (에디터에서 수정 가능)
    DashDistance = 600.f; // 돌진 거리 (유닛)
    DashDuration = 0.2f;  // 돌진 시간 (초)

    // Knockback 했을때 밀려날 수치
    KnockbackScale = 2000.f; // 충돌한 상대가 밀려나는 값

    // 애님 노티파이 설정
    AnimNotifyTime = 0.00001f;

    bIsDashing = false;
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

        // FHitResult를 사용하여 Overlap 검사와 유사한 결과 얻기
        TArray<FHitResult> HitResults;
        FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(SleyAttack), false, this);

        bool bHit = GetWorld()->SweepMultiByChannel(
            HitResults,
            MyLocation,
            MyLocation, // 시작과 끝을 동일하게 하여 정적 오버랩 검사처럼 사용
            FQuat::Identity,
            ECC_Pawn,    // Pawn 충돌 채널 (필요시 수정)
            FCollisionShape::MakeSphere(AttackRadius),
            QueryParams
        );

        const float AttackDamage = Stat->GetTotalStat().AttackDamage;

        // 각 Hit 결과에 대해 슬리의 전방 50도 범위 내에 있으면 데미지 적용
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

        // (중복 검사 코드 예제 – 필요에 따라 정리 가능)
        for (auto& Hit : HitResults)
        {
            AActor* OtherActor = Hit.GetActor();
            if (OtherActor && OtherActor != this)
            {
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

void AWTCharacterSley::ExecuteSkill()
{
    // 돌진 시작 전에 dashing 플래그 설정
    bIsDashing = true;

    GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
    // 현재 진행 방향을 기준으로 돌진
    FVector DashDirection = GetActorForwardVector();
    // 필요한 속도 = 거리 / 지속시간
    float DashSpeed = DashDistance / DashDuration;

    // LaunchCharacter를 사용하여 돌진 효과 적용
    LaunchCharacter(DashDirection * DashSpeed, true, true);

    // 돌진 지속시간 후, 이동 정지 및 dashing 플래그 해제
    FTimerHandle StopDashHandle;
    GetWorldTimerManager().SetTimer(StopDashHandle, this, &AWTCharacterSley::StopDashing, DashDuration, false);

    UE_LOG(LogTemp, Log, TEXT("Sley executed dash: Distance=%f, Duration=%f, Speed=%f"), DashDistance, DashDuration, DashSpeed);
}

void AWTCharacterSley::StopDashing()
{
    if (GetCharacterMovement())
    {
        GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);
    }
    bIsDashing = false;
}

// 돌진 중 충돌 시 호출되는 함수: 다른 플레이어 캐릭터(APawn)와 충돌하면 knockback 효과 적용
void AWTCharacterSley::NotifyHit(
    UPrimitiveComponent* MyComp, AActor* Other,
    UPrimitiveComponent* OtherComp, bool bSelfMoved,
    FVector HitLocation, FVector HitNormal,
    FVector NormalImpulse, const FHitResult& Hit)
{
    Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);

    // 돌진 중이고, 자신이 아닌 다른 Pawn과 충돌한 경우
    if (bIsDashing && Other && Other != this && Other->IsA(APawn::StaticClass()))
    {
        ACharacter* OtherCharacter = Cast<ACharacter>(Other);
        if (OtherCharacter)
        {
            // 슬리의 진행 방향으로 KnockbackDistance 크기의 속도를 부여하여 knockback 효과 적용
            FVector KnockbackVelocity = GetActorForwardVector() * KnockbackScale;
            OtherCharacter->LaunchCharacter(KnockbackVelocity, true, true);

            UE_LOG(LogTemp, Log, TEXT("Knockback applied to %s with velocity %s"),
                *OtherCharacter->GetName(), *KnockbackVelocity.ToString());
        }
    }
}
