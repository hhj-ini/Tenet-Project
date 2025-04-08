// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/WTCharacterBase.h"
#include "InputActionValue.h"
#include "Interface/WTCharacterHUDInterface.h"
#include "WTCharacterPlayer.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTCharacterPlayer : public AWTCharacterBase, public IWTCharacterHUDInterface
{
	GENERATED_BODY()
	
public:
	AWTCharacterPlayer();

protected:
	virtual void BeginPlay() override;

	void Tick(float DeltaTime);

public:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	bool IsInvertInputEnabled() const { return bInvertInput; }
// Character Control Section
protected:
	void ChangeCharacterControl();
	void SetCharacterControl(ECharacterControlType NewCharacterControlType);
	virtual void SetCharacterControlData(const class UWTCharacterControlData* CharacterControlData) override;

// Camera Section
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UCameraComponent> FollowCamera;

protected:
	bool bVerticalFollowOnly = false;
	float FixedHorizontalCoordinate = 0.0f;

private:
	bool bInvertInput = false;

// Input Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> ChangeControlAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> ShoulderMoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> ShoulderLookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> TopMoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> AttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, Meta = (AllowPrivateAccess = "true"))
	TObjectPtr<class UInputAction> SkillAction;

	void ShoulderMove(const FInputActionValue& Value);
	void ShoulderLook(const FInputActionValue& Value);

	void TopMove(const FInputActionValue& Value);

	ECharacterControlType CurrentCharacterControlType;

// Player Skill & Attack Section
public:
	virtual void Skill() override;
	virtual void Skill(FVector CastLocation) override;

	virtual void Attack();

	// 각도를 받아 해당방향으로 공격하는 함수, 구현 완료 시 Attack을 대체
	virtual void AttackWithDirection(float AttackAngleDegrees); 

// Damage Apply Section
protected:
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

// UI Section
protected:
	virtual void SetupHUDWidget(class UWTHUDWidget* InHUDWidget) override;

// Attack Replecation Section / 
protected:
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerRPCAttack(FRotator NewRotation, float AttackTime);


	// Attack Validation Section
protected:
	float LastAttackTime = 0.0f;	// 서버에서만 검증용으로 사용. 
};
