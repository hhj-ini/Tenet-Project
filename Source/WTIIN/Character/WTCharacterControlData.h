// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "WTCharacterControlData.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API UWTCharacterControlData : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UWTCharacterControlData();

	UPROPERTY(EditAnywhere, Category = Pawn)
	uint32 bUseControllerRotationYaw : 1;

	UPROPERTY(EditAnywhere, Category = CharacterMovement)
	uint32 bOrientRotationToMovement : 1;

	UPROPERTY(EditAnywhere, Category = CharacterMovement)
	uint32 bUseControllerDesiredRotation : 1;

	UPROPERTY(EditAnywhere, Category = CharacterMovement)
	FRotator RotationRate;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input)
	TObjectPtr<class UInputMappingContext> InputMappingContext;

	// SpringArm Data
	UPROPERTY(EditAnywhere, Category = SpringArm)
	float TargetArmLength;

	UPROPERTY(EditAnywhere, Category = SpringArm)
	FRotator RelativeRotation;

	UPROPERTY(EditAnywhere, Category = SpringArm)
	uint32 bUsePawnControlRotation : 1;

	UPROPERTY(EditAnywhere, Category = SpringArm)
	uint32 bInheritPitch : 1;

	UPROPERTY(EditAnywhere, Category = SpringArm)
	uint32 bInheritYaw : 1;

	UPROPERTY(EditAnywhere, Category = SpringArm)
	uint32 bInheritRoll : 1;

	UPROPERTY(EditAnywhere, Category = SpringArm)
	uint32 bDoCollisionTest : 1;

	// CameraCustomization for Top Mode
	UPROPERTY(EditAnywhere, Category = CameraCustomization)
	bool bVerticalFollowOnly; 

	UPROPERTY(EditAnywhere, Category = CameraCustomization, meta = (EditCondition = bVerticalFollowOnly))
	float FixedHorizontalCoordinate; 

	UPROPERTY(EditAnywhere, Category = CameraCustomization, meta = (DisplayName = "Top Mode View Rotation"))
	FRotator TopViewRotation;

	UPROPERTY(EditAnywhere, Category = CameraCustomization, meta = (DisplayName = "Top Mode Camera X Offset"))
	float TopCameraXOffset;

	UPROPERTY(EditAnywhere, Category = CameraCustomization, meta = (DisplayName = "Top Mode Camera Z Offset"))
	float TopCameraZOffset;
};
