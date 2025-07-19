// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTTutorialEnemyCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "UI/WTHpBarWidget.h"
#include "UI/WTEnergyBarWidget.h"

AWTTutorialEnemyCharacter::AWTTutorialEnemyCharacter()
{
	bIsPracticeMode = false;
}

void AWTTutorialEnemyCharacter::SetPracticeMode(bool Mode)
{
	if (Mode)
	{
		GetWorldTimerManager().SetTimer(HandleHPTimerHandle, this, &AWTTutorialEnemyCharacter::SetHPMax, 1.f, true);
	}
	else
	{
		if (HandleHPTimerHandle.IsValid())
		{
			GetWorldTimerManager().ClearTimer(HandleHPTimerHandle);
		}
	}
}

void AWTTutorialEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	// GetController() 대신 항상 로컬 PC를 가져옴
	APlayerController* LocalPC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (LocalPC)
	{
		OverlayBar = CreateWidget<UOverlayBarWidget>(LocalPC, OverlayBarClass);
		OverlayBar->AddToViewport(0);
		
		if (OverlayBar->HpBar)
		{
			OverlayBar->HpBar->SetMaxHp(Stat->GetTotalStat().MaxHp);
			OverlayBar->HpBar->UpdateHpBar(Stat->GetCurrentHp());
			Stat->OnHpChanged.AddUObject(OverlayBar->HpBar, &UWTHpBarWidget::UpdateHpBar);
		}

		if (OverlayBar->EnergyBar)
		{
			OverlayBar->EnergyBar->SetMaxEnergy(Stat->GetTotalStat().MaxEnergy);
			OverlayBar->EnergyBar->UpdateEnergyBar(Stat->GetCurrentEnergy());
			Stat->OnEnergyChanged.AddUObject(OverlayBar->EnergyBar, &UWTEnergyBarWidget::UpdateEnergyBar);
		}
	}

	OverlayBar->SetVisibility(ESlateVisibility::Visible);
	bOverlayShown = true;
}

void AWTTutorialEnemyCharacter::SetDead()
{
	Super::SetDead();
	OnTutorialEnemyDied.Broadcast(this);
	UE_LOG(LogTemp, Warning, TEXT("SetDead - OnTutorialEnemyDied.Broadcast"));
}

void AWTTutorialEnemyCharacter::OnRespawnTimeExpired()
{
}

void AWTTutorialEnemyCharacter::SetHPMax()
{
	Stat->SetCurrentHp(Stat->GetBaseStat().MaxHp);
}
