// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WTPortalIndicator.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UMaterialInstanceDynamic;

UCLASS()
class WTIIN_API AWTPortalIndicator : public AActor
{
    GENERATED_BODY()

public:
    AWTPortalIndicator();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    // Mesh for the portal indicator (translucent)
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Indicator")
    UStaticMeshComponent* MeshComp;

    // Overlap box to detect invalid placement
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Indicator")
    UBoxComponent* OverlapComp;

    // Dynamic material to change color parameter
    UPROPERTY()
    UMaterialInstanceDynamic* DynMaterial;

    // Update world position (projects to ground)
    void UpdateLocation(const FVector& DesiredLocation);

    // Overlap callbacks
    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);

    UFUNCTION()
    void OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

    // 오버랩이 없으면 설치 가능
    bool IsPlacementValid() const { return !bIsOverlapping; }

private:
    bool bIsOverlapping;
    void UpdateColor();
};