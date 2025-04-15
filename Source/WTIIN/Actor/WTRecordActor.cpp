// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTRecordActor.h"

#include "GeometryCollection/GeometryCollectionComponent.h"
#include "GeometryCollection/GeometryCollectionObject.h"


AWTRecordActor::AWTRecordActor()
{
	// Geometry Collection load
	static ConstructorHelpers::FObjectFinder<UGeometryCollection> GCAsset(TEXT("/Game/WTIIN/Chaos/GC_BreakableBlock.GC_BreakableBlock"));
	if (GCAsset.Succeeded())
	{
		GeometryAsset = GCAsset.Object;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("GCAsset not found"));
	}
}

void AWTRecordActor::BeginPlay()
{
	GetGeometryCollectionComponent()->SetRestCollection(GeometryAsset);
}
