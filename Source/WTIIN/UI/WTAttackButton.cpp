// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTAttackButton.h"
#include "Components/Button.h"
#include "Player/WTPlayerController.h"

void UWTAttackButton::NativeConstruct()
{
	Super::NativeConstruct();

	if (AttackButton)
	{
		AttackButton->OnClicked.AddDynamic(this, &UWTAttackButton::OnAttackButtonClicked);
	}
}

void UWTAttackButton::OnAttackButtonClicked()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC);
		if (WTPC)
		{
			WTPC->Attack();
		}
	}
}
