// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "WTSkillStatusEffect.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTSkillStatusEffect : public UObject
{
	GENERATED_BODY()

public:
	// 효과 타입을 반환하는 함수 (기본은 "None")
	virtual FName GetEffectType() const { return FName("None"); }

	// 효과를 적용할 대상에게 효과를 부여합니다.
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SkillEffect")
	void ApplyEffect(AActor* Target);
	virtual void ApplyEffect_Implementation(AActor* Target);

	// 효과를 제거하여 대상의 상태를 복원합니다.
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SkillEffect")
	void RemoveEffect(AActor* Target);
	virtual void RemoveEffect_Implementation(AActor* Target);

	// (옵션) 매 프레임 효과를 업데이트합니다.
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SkillEffect")
	void TickEffect(AActor* Target, float DeltaTime, AActor* SkillOnwer);
	virtual void TickEffect_Implementation(AActor* Target, float DeltaTime, AActor* SkillOnwer);
};
