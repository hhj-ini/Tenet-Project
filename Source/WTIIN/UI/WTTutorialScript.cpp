// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTTutorialScript.h"
#include "Player/WTTutorialController.h"
#include "Containers/Queue.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Components/Border.h"
#include "Game/WTTutorialGamemode.h"
#include "Kismet/GameplayStatics.h"
#include "WTInput.h"
#include "WTEnum.h"

void UWTTutorialScript::NativeConstruct()
{
	Super::NativeConstruct();

	WTInputClass = StaticLoadClass(UUserWidget::StaticClass(), nullptr, TEXT("/Game/WTIIN/UI/WBP_Input.WBP_Input_C"));

	APlayerController* PC = GetOwningPlayer();  
	if (PC)
	{
		AWTTutorialController* WTPC = Cast<AWTTutorialController>(PC);
		if (WTPC) WTPC->SetControllerInput(false);
	}

	if (NextButton)
	{
		NextButton->OnClicked.RemoveDynamic(this, &UWTTutorialScript::OnNextButtonClicked);
		NextButton->OnClicked.AddDynamic(this, &UWTTutorialScript::OnNextButtonClicked);
	}
}

void UWTTutorialScript::NativeDestruct()
{
	if (NextButton)
	{
		NextButton->OnClicked.RemoveDynamic(this, &UWTTutorialScript::OnNextButtonClicked);
	}
	Super::NativeDestruct();
}

void UWTTutorialScript::UpdateScript()
{
	// 1) 남은 대사가 있으면 먼저 보여주기
	if (!ScriptQueue.IsEmpty())
	{
		FString NextLine;
		ScriptQueue.Dequeue(NextLine);
		if (ScriptText)
		{
			ScriptText->SetText(FText::FromString(NextLine));
		}
		return;
	}

	// 2) 대사가 모두 재생된 뒤에 GameMode 로직 실행
	AGameModeBase* CurrentGameMode = GetWorld()->GetAuthGameMode();

	AWTTutorialGamemode* GM;
	if (CurrentGameMode) GM = Cast<AWTTutorialGamemode>(CurrentGameMode);

	AWTTutorialController* WTPC;
		
	if (GM)
	{
		switch (GM->CurrentStatus)
		{
		case ETutorialStatus::InputName:
			if (WTInputClass)
			{
				UWTInput* InputWidget = CreateWidget<UWTInput>(GetWorld(), WTInputClass);
				if (InputWidget)
				{
					InputWidget->AddToViewport();
					GM->RegisterInputWidget(InputWidget);
				}
			}
			else if (GM->CurrentStatus == ETutorialStatus::UseSkill)
			{
				GM->SetBAIndicatorVisible(true);
			}
			else if (GM->CurrentStatus == ETutorialStatus::End)
			{
				WTPC = Cast<AWTTutorialController>(GetOwningPlayer());
				if (WTPC)
				{
					WTPC->TutorialEndWait();
				}
				GM->OpenMainMenu();
			}
			break;

		case ETutorialStatus::End:
			WTPC = Cast<AWTTutorialController>(GetOwningPlayer());
			if (WTPC)
			{
				WTPC->TutorialEndWait();
			}
			GM->OpenMainMenu();
			break;
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("UpdateScript: GameMode is null on client. Skipping GM logic."));
	}

	// 3) 스크립트 위젯 제거 및 입력 잠금 해제
	RemoveFromParent();
	WTPC = Cast<AWTTutorialController>(GetOwningPlayer());
	if (WTPC)
	{
		WTPC->SetControllerInput(true);
	}
}


void UWTTutorialScript::OnNextButtonClicked()
{
	PlayNextScriptSound();
	UpdateScript();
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