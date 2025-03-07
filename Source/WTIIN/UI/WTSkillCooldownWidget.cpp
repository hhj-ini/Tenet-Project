#include "UI/WTSkillCooldownWidget.h"
#include "Components/TextBlock.h"
#include "GameFramework/PlayerController.h"
#include "Character/WTCharacterBase.h"  // 캐릭터 클래스로 캐스팅하기 위함

// 로그 확인
#include "WTIIN.h"

void UWTSkillCooldownWidget::NativeConstruct()
{
	Super::NativeConstruct();

	UE_LOG(LogWTNetwork, Log, TEXT("%s %s"), Log_GetFuncName, *GetOwningPlayer()->GetName());

	CooldownText = Cast<UTextBlock>(GetWidgetFromName(TEXT("CooldownText")));
	check(CooldownText);

	CooldownText->SetText(FText::FromString(TEXT("Ready")));


	// 각 플레이어에 할당.
	IWTCharacterWidgetInterface* CharacterWidget = Cast<IWTCharacterWidgetInterface>(OwningActor);
	if (CharacterWidget)
	{
		CharacterWidget->SetupCharacterWidget(this);
	}



	// Player Binding
	//if (APlayerController* PC = GetOwningPlayer())
	//{
	//    if (APawn* Pawn = PC->GetPawn())
	//    {
	//        if (AWTCharacterBase* Character = Cast<AWTCharacterBase>(Pawn))
	//        {
	//            Character->OnSkillCooldownStarted.AddUObject(this, &UWTSkillCooldownWidget::OnSkillCooldownStartedHandler);
	//            Character->OnSkillCooldownUpdated.AddUObject(this, &UWTSkillCooldownWidget::OnSkillCooldownUpdatedHandler);
	//            Character->OnSkillCooldownFinished.AddUObject(this, &UWTSkillCooldownWidget::OnSkillCooldownFinishedHandler);
	//        }
	//    }
	//}
}

void UWTSkillCooldownWidget::SetMaxCooldown(float InMaxCooldown)
{
	CooldownText->SetText(FText::FromString(FString::Printf(TEXT("%.1f"), InMaxCooldown)));
}

void UWTSkillCooldownWidget::UpdateCooldown(float RemainingTime)
{

	if (RemainingTime <= 0.f)
	{
	    ResetCooldown();
	    return;
	}

	CooldownText->SetText(FText::FromString(FString::Printf(TEXT("%.1f"), RemainingTime)));
}

void UWTSkillCooldownWidget::ResetCooldown()
{
	CooldownText->SetText(FText::FromString(TEXT("Ready")));
}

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
