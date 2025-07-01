// Fill out your copyright notice in the Description page of Project Settings.


#include "WTGameOver.h"

void UWTGameOver::NativeConstruct()
{
	FTimerHandle RemoveTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(RemoveTimerHandle, FTimerDelegate::CreateLambda([this]()
		{
			this->RemoveFromParent();
		}), 3.0f, false);
}
