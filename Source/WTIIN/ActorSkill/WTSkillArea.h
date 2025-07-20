// WTSkillArea.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraSystem.h"
#include "NiagaraComponent.h"
#include "ActorSkill/WTSkillStatusEffect.h"
#include "WTSkillArea.generated.h"

UCLASS()
class WTIIN_API AWTSkillArea : public AActor
{
	GENERATED_BODY()

public:
	AWTSkillArea();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaTIme) override;

public:
	// InOwner, BaseMaterial, 영역 반지름, 지속시간, 그리고 효과 타입(문자열, 디폴트로 "Freeze"를 전달)
	void InitializeSkillArea(AActor* InOwner, class UMaterialInstance* BaseMaterial, float InSkillRadius, float InLifeTime, FName InEffectType);

	void SetSkillEffectClasses(const TArray<TSubclassOf<UWTSkillStatusEffect>>& NewClasses);

protected:

	// 기본 컴포넌트
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	class USphereComponent* CollisionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	class UStaticMeshComponent* BaseVisualComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	class UMaterialInstanceDynamic* DynamicMaterial;

	// 사용자 설정 파라미터 (Niagara VFX)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|VFX")
	FLinearColor SphereColor1 = FLinearColor::Red;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|VFX")
	FLinearColor SphereColor2 = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|VFX")
	float SphereSize = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill|VFX")
	float SphereLifeTime = 1.0f;

	// Niagara 에셋 & 컴포넌트
	UPROPERTY(EditDefaultsOnly, Category = "Skill|VFX")
	UNiagaraSystem* SkillNiagaraSystem;

	UPROPERTY(VisibleAnywhere, Category = "Skill|VFX")
	UNiagaraComponent* SkillNiagaraComponent;

	// 스킬 로직
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	AActor* SkillOwner;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	float SkillRadius;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	float LifeTime;

	// 전달받은 효과 타입 (참고용, 효과 인스턴스 생성 시 fallback 용도로 사용)
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skill")
	FName EffectType;

	// 영역 내에서 감지된 액터들
	UPROPERTY()
	TSet<AActor*> DetectedActors;

	FTimerHandle PlayerDetectionTimer;
	UPROPERTY()
	int32 DetectionCount = 0;

	// 디버그 로그 출력 여부 (에디터에서 조절 가능)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	bool bDebugEnabled = true;

	UFUNCTION()
	void PrintDetectedPlayers();

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	// 적용할 효과 클래스들. 비어있으면 디폴트로 Freeze 효과가 사용됨.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Skill")
	TArray<TSubclassOf<UWTSkillStatusEffect>> SkillEffectClasses;

	// 생성된 효과 인스턴스들
	UPROPERTY()
	TArray<UWTSkillStatusEffect*> SkillEffects;
};
