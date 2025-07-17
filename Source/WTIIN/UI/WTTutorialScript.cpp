// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTTutorialScript.h"
#include "Player/WTTutorialController.h"
#include "Containers/Queue.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"
#include "Game/WTTutorialGamemode.h"
#include "Kismet/GameplayStatics.h"
#include "WTInput.h"
#include "WTEnum.h"

void UWTTutorialScript::NativeConstruct()
{
	WTInputClass = StaticLoadClass(UUserWidget::StaticClass(), nullptr, TEXT("/Game/WTIIN/UI/WBP_Input.WBP_Input_C"));

	APlayerController* PC = GetOwningPlayer();  
	if (PC)
	{
		AWTTutorialController* WTPC = Cast<AWTTutorialController>(PC);
		if (WTPC) WTPC->SetControllerInput(false);
	}
}

void UWTTutorialScript::UpdateScript()
{
	FString Script;

	// AWTTutorialGamemode* GM = Cast<AWTTutorialGamemode>(UGameplayStatics::GetGameMode(GetWorld()));
	AGameModeBase* CurrentGameMode = GetWorld()->GetAuthGameMode();
	AWTTutorialGamemode* GM = Cast<AWTTutorialGamemode>(CurrentGameMode);

	FString CurrentStatusString = UEnum::GetValueAsString(GM->CurrentStatus);
	UE_LOG(LogTemp, Warning, TEXT("현재 튜토리얼 상태: %s"), *CurrentStatusString);

	if (ScriptQueue.IsEmpty())
	{
		if (GM)
		{
			if (GM->CurrentStatus == ETutorialStatus::InputName)
			{
				// 이미 이름이 저장되어 있을 때
				if (UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
				{
					RemoveFromParent();
					GM->ChangeStatus(ETutorialStatus::MoveForward);
				}
				// 이름이 저장되어있지 않을 때
				else
				{
					if (WTInputClass)
					{
						UWTInput* InputWidget = CreateWidget<UWTInput>(GetWorld(), WTInputClass);
						if (InputWidget)
						{
							InputWidget->AddToViewport();
							GM->RegisterInputWidget(InputWidget);
							UE_LOG(LogTemp, Warning, TEXT("InputWidget Added And Registered"));
						}
					}
				}
			}
			if (GM->CurrentStatus == ETutorialStatus::End)
			{
				GM->OpenMainMenu();
			}
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("TutorialScript - Invalid GM"));
		}

		RemoveFromParent();
		APlayerController* PC = GetOwningPlayer();
		if (PC)
		{
			AWTTutorialController* WTPC = Cast<AWTTutorialController>(PC);
			if (WTPC) WTPC->SetControllerInput(true);
		}
	}
	else
	{
		ScriptQueue.Dequeue(Script);
		ScriptText->SetText(FText::FromString(Script));
	}
}

FReply UWTTutorialScript::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		UE_LOG(LogTemp, Warning, TEXT("Border clicked or touched"));
		UpdateScript();

		return FReply::Handled();
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UWTTutorialScript::AddScript(ETutorialStatus Status)
{
	FString Script;
	switch (Status)
	{
	case ETutorialStatus::InputName:
		if (UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
		{
			Script = TEXT("다시 만났구나~");
			ScriptQueue.Enqueue(Script);
		}
		else
		{
			Script = TEXT("안녕~ 나는 리코야!");
			ScriptQueue.Enqueue(Script);
			Script = TEXT("네 이름은 뭐야?");
			ScriptQueue.Enqueue(Script);
		}
		
		break;

	case ETutorialStatus::MoveForward:
		Script = TEXT("만나서 반가워!!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("지금부터 게임을\n어떻게 하는지 알려줄게~!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("왼쪽에 있는 컨트롤러를\n움직여서 앞으로 이동해볼래?");
		ScriptQueue.Enqueue(Script);
		break;

	case ETutorialStatus::AttackBA:
		Script = TEXT("아주 잘했어!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("어라? 길이 벽으로\n막혀있잖아?");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("공격 버튼을 눌러서\n벽을 공격해봐!");
		ScriptQueue.Enqueue(Script);
		break;
		
	case ETutorialStatus::AttackNPC:
		Script = TEXT("좋았어~!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("앞에 적 플레이어가 있어!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("공격해서 처치해보자~!");
		ScriptQueue.Enqueue(Script);
		break;

	case ETutorialStatus::UseSkill:
		Script = TEXT("적을 공격했더니\n마나가 모두 채워졌어~");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("부서진 벽이 있던 자리에\n스킬을 사용해볼까?");
		ScriptQueue.Enqueue(Script);
		break;

	case ETutorialStatus::End:
		Script = TEXT("시간을 되돌리다니\n난 역시 대단해!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("캐릭터마다 가진 능력이\n다르니 여러가지 플레이해보는 걸\n추천할게~!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("그럼 안녕!");
		ScriptQueue.Enqueue(Script);
		break;
	}

	UpdateScript();
}
