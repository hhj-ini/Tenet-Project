

#pragma once

#include "CoreMinimal.h"
#include "ActorProjectile/WTProjectile.h"

// Niagara
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"

#include "WTProjectileDescent.generated.h"

UCLASS()
class WTIIN_API AWTProjectileDescent : public AWTProjectile
{
    GENERATED_BODY()

public:
    AWTProjectileDescent();

protected:
    virtual void Tick(float DeltaTime) override;

    virtual void BeginPlay() override;

protected:
    // 발사 시 점화할 Niagara 컴포넌트
    UPROPERTY(VisibleAnywhere, Category = "VFX")
    UNiagaraComponent* FireEffectComponent;

    UPROPERTY(VisibleAnywhere, Category = "VFX")
    UNiagaraSystem* HitEffect;

    virtual void SpawnHitEffect() override;

private:
    float ElapsedTime = 0.f;
    FVector InitialForwardVector;

    UPROPERTY(EditAnywhere, Category = "Movement")
    float CurveAmplitude = 100.f;

    float AccumulatedDistance = 0.f;

};
