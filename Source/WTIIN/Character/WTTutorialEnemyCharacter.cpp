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

    // 1) 필수 UClass/컴포넌트 확인
    if (!OverlayBarClass)
    {
        UE_LOG(LogTemp, Error, TEXT("[%s] OverlayBarClass is null"), *GetName());
        return;
    }
    if (!Stat)
    {
        UE_LOG(LogTemp, Error, TEXT("[%s] Stat component is null"), *GetName());
        return;
    }

    // 2) 로컬 플레이어 컨트롤러 가져오기
    APlayerController* LocalPC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
    if (!LocalPC)
    {
        UE_LOG(LogTemp, Error, TEXT("[%s] Failed to get LocalPC"), *GetName());
        return;
    }

    // 3) 위젯 생성 & 초기화
    OverlayBar = CreateWidget<UOverlayBarWidget>(LocalPC, OverlayBarClass);
    if (!OverlayBar)
    {
        UE_LOG(LogTemp, Error, TEXT("[%s] Failed to create OverlayBar widget"), *GetName());
        return;
    }
    OverlayBar->AddToViewport(0);

    // 4) HpBar 링크
    if (OverlayBar->HpBar)
    {
        const auto Total = Stat->GetTotalStat();
        OverlayBar->HpBar->SetMaxHp(Total.MaxHp);
        OverlayBar->HpBar->UpdateHpBar(Stat->GetCurrentHp());
        Stat->OnHpChanged.AddUObject(OverlayBar->HpBar, &UWTHpBarWidget::UpdateHpBar);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[%s] OverlayBar->HpBar is null"), *GetName());
    }

    // 5) EnergyBar 링크
    if (OverlayBar->EnergyBar)
    {
        const auto Total = Stat->GetTotalStat();
        OverlayBar->EnergyBar->SetMaxEnergy(Total.MaxEnergy);
        OverlayBar->EnergyBar->UpdateEnergyBar(Stat->GetCurrentEnergy());
        Stat->OnEnergyChanged.AddUObject(OverlayBar->EnergyBar, &UWTEnergyBarWidget::UpdateEnergyBar);
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("[%s] OverlayBar->EnergyBar is null"), *GetName());
    }

    // 6) 가시성 설정
    OverlayBar->SetVisibility(ESlateVisibility::Visible);
    bOverlayShown = true;
}

void AWTTutorialEnemyCharacter::SetDead()
{
	Super::SetDead();
	OnTutorialEnemyDied.Broadcast(this);
}

void AWTTutorialEnemyCharacter::OnRespawnTimeExpired()
{
}

void AWTTutorialEnemyCharacter::SetHPMax()
{
	Stat->SetCurrentHp(Stat->GetBaseStat().MaxHp);
    UE_LOG(LogTemp, Warning, TEXT("AWTTutorialEnemyCharacter::SetHPMax - MaxHP: %f | CurrentHp: %f"), Stat->GetBaseStat().MaxHp, Stat->GetCurrentHp());
}
