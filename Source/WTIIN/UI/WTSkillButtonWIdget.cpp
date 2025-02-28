// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSkillButtonWIdget.h"
#include "Components/Button.h"
#include "Player/WTPlayerController.h"

void UWTSkillButtonWIdget::NativeConstruct()
{
	Super::NativeConstruct();

	if (SkillButton)
	{
		SkillButton->OnClicked.AddDynamic(this, &UWTSkillButtonWIdget::OnSkillButtonClicked);
	}
}

void UWTSkillButtonWIdget::OnSkillButtonClicked()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		AWTPlayerController* WTPC = Cast<AWTPlayerController>(PC);
		if (WTPC)
		{
			WTPC->Skill();
		}
	}
}
