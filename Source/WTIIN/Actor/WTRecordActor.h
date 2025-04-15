// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GeometryCollection/GeometryCollectionActor.h"
#include "WTRecordActor.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTRecordActor : public AGeometryCollectionActor
{
	GENERATED_BODY()
	
	
public:
	AWTRecordActor();

protected:
	virtual void BeginPlay() override;
	
private:
	UPROPERTY(EditAnywhere, Category = "Geometry Collection")
	TObjectPtr<class UGeometryCollection> GeometryAsset;
};
