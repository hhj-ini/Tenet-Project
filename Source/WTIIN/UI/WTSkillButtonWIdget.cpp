// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTSkillButtonWIdget.h"
#include "Components/Button.h"
#include "Player/WTPlayerController.h"
#include "Blueprint/DragDropOperation.h"

void UWTSkillButtonWIdget::NativeConstruct()
{
	Super::NativeConstruct();

	if (SkillButton)
	{
		SkillButton->OnClicked.AddDynamic(this, &UWTSkillButtonWIdget::OnSkillButtonClicked);
	}
}

void UWTSkillButtonWIdget::NativeOnDragDetected(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent, UDragDropOperation*& OutOperation)
{
	UDragDropOperation* DragOp = NewObject<UDragDropOperation>();
	DragOp->DefaultDragVisual = this;
	OutOperation = DragOp;

	UE_LOG(LogTemp, Warning, TEXT("Skill Button Drag Started"));
}

bool UWTSkillButtonWIdget::NativeOnDrop(const FGeometry& MyGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	UE_LOG(LogTemp, Warning, TEXT("Skill Dropped at: %s"), *InDragDropEvent.GetScreenSpacePosition().ToString());
	return true;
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
