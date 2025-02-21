#include "UI/WTSkillCooldownWidget.h"
#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"
#include "Character/WTCharacterBase.h"  // 캐릭터 클래스로 캐스팅하기 위함

void UWTSkillCooldownWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// UMG 위젯 트리에서 TextBlock 가져오기
	CooldownText = Cast<UTextBlock>(GetWidgetFromName(TEXT("CooldownText")));
	check(CooldownText);

	// 초기 상태는 "Ready"
	CooldownText->SetText(FText::FromString(TEXT("Ready")));

	// 델리게이트 구독: 소유 플레이어의 캐릭터를 가져와서 바인딩
	if (APlayerController* PC = GetOwningPlayer())
	{
	    if (APawn* Pawn = PC->GetPawn())
	    {
	        if (AWTCharacterBase* Character = Cast<AWTCharacterBase>(Pawn))
	        {
	            Character->OnSkillCooldownStarted.AddUObject(this, &UWTSkillCooldownWidget::OnSkillCooldownStartedHandler);
	            Character->OnSkillCooldownUpdated.AddUObject(this, &UWTSkillCooldownWidget::OnSkillCooldownUpdatedHandler);
	            Character->OnSkillCooldownFinished.AddUObject(this, &UWTSkillCooldownWidget::OnSkillCooldownFinishedHandler);
	        }
	    }
	}
}

void UWTSkillCooldownWidget::SetMaxCooldown(float InMaxCooldown)
{
	// 쿨다운 시작 시, TextBlock에 최대 시간 표시 (소수점 한 자리)
	CooldownText->SetText(FText::FromString(FString::Printf(TEXT("%.1f"), InMaxCooldown)));
}

void UWTSkillCooldownWidget::UpdateCooldown(float RemainingTime)
{
	// 남은 시간이 0 이하이면 Ready로 처리
	if (RemainingTime <= 0.f)
	{
	    ResetCooldown();
	    return;
	}
	// TextBlock에 남은 시간 업데이트 (소수점 한 자리)
	CooldownText->SetText(FText::FromString(FString::Printf(TEXT("%.1f"), RemainingTime)));
}

void UWTSkillCooldownWidget::ResetCooldown()
{
	CooldownText->SetText(FText::FromString(TEXT("Ready")));
}

// 델리게이트 핸들러들
void UWTSkillCooldownWidget::OnSkillCooldownStartedHandler(float TotalCooldown)
{
    SetMaxCooldown(TotalCooldown);
}

void UWTSkillCooldownWidget::OnSkillCooldownUpdatedHandler(float RemainingTime)
{
    UpdateCooldown(RemainingTime);
}

void UWTSkillCooldownWidget::OnSkillCooldownFinishedHandler()
{
    ResetCooldown();
}
