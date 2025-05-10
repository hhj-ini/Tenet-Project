// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterControlData.h"

UWTCharacterControlData::UWTCharacterControlData()
{
	// Camera Default Settings
	TargetArmLength = 400.0f;

	// Top Mode Default Settings
	TopViewRotation = FRotator(0.0f, -80.0f, 0.0f);
	TopCameraXOffset = 10.f;
	TopCameraZOffset = 1000.f;
}
