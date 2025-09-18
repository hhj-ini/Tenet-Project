// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTEnum.h"
#include "GameFramework/Actor.h"
#include "WTCharacterPreviewActor.generated.h"


UCLASS()
class WTIIN_API AWTCharacterPreviewActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AWTCharacterPreviewActor();

	virtual void Tick(float DeltaTime) override;

public:
	ECharacterType MyCharacterType;

	UFUNCTION()
	void SetPreviewCharacter(ECharacterType Character);

	// True - Win / False - Defeat
	UFUNCTION(BlueprintCallable)
	void SetBattleResult(bool Result);

	UFUNCTION()
	void SetIdle();

	UPROPERTY(VisibleAnywhere)
	class USceneCaptureComponent2D* SceneCaptureColor;	
	
	UPROPERTY(VisibleAnywhere)
	class USceneCaptureComponent2D* SceneCaptureDepth;

	UPROPERTY(EditAnywhere)
	UTextureRenderTarget2D* RenderTarget;

	UPROPERTY(VisibleAnywhere)
	class USpotLightComponent* SpotLight;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* SkeletalMesh;

	UPROPERTY(VisibleAnywhere)
	USceneComponent* CameraPosition;

	UPROPERTY(EditDefaultsOnly, Category = "Outline")
	UMaterialInterface* OutlinePostProcess = nullptr;

	UPROPERTY(EditDefaultsOnly, Category = "Outline")
	UMaterialInterface* MaskPostProcessMaterial = nullptr;
private:
	// Animation Section
	UPROPERTY()
	UAnimSequence* AnimationToPlay;
};
