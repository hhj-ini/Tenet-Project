// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/OverlayBarWidget.h"
#include "Components/TextBlock.h"

void UOverlayBarWidget::SetNickname(FString InName)
{
	NickName->SetText(FText::FromString(InName));
}

void UOverlayBarWidget::SetNicknameVisibility(ESlateVisibility InVisibility)
{
	NickName->SetVisibility(InVisibility);
}
