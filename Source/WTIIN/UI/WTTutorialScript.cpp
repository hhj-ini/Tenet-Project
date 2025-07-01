// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTTutorialScript.h"
#include "Player/WTTutorialController.h"
#include "Containers/Queue.h"
#include "Components/TextBlock.h"
#include "Components/Border.h"

void UWTTutorialScript::NativeConstruct()
{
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

	if (ScriptQueue.IsEmpty())
	{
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
	case ETutorialStatus::MoveForward:
		Script = TEXT("안녕~ 나는 리코야!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("지금부터 게임을 어떻게 하는지 알려줄게~!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("왼쪽에 있는 컨트롤러를 움직여서 앞으로 이동해볼래?");
		ScriptQueue.Enqueue(Script);
		break;

	case ETutorialStatus::AttackBA:
		Script = TEXT("아주 잘했어!");
		ScriptQueue.Enqueue(Script);
		UE_LOG(LogTemp, Warning, TEXT("Enqueued Script: %s"), *Script);
		Script = TEXT("어라? 앞이 벽으로 막혔잖아?");
		ScriptQueue.Enqueue(Script);
		UE_LOG(LogTemp, Warning, TEXT("Enqueued Script: %s"), *Script);
		Script = TEXT("공격 버튼을 눌러서 벽을 공격해봐!");
		ScriptQueue.Enqueue(Script);
		UE_LOG(LogTemp, Warning, TEXT("Enqueued Script: %s"), *Script);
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
		Script = TEXT("적을 공격했더니 마나가 모두 채워졌어~");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("부서진 벽이 있던 자리에 스킬을 사용해볼까?");
		ScriptQueue.Enqueue(Script);
		break;

	case ETutorialStatus::End:
		Script = TEXT("시간을 되돌리다니 난 역시 대단해!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("캐릭터마다 가진 능력이 다르니 여러가지 플레이해보는 걸 추천할게~!");
		ScriptQueue.Enqueue(Script);
		Script = TEXT("그럼 안녕!");
		ScriptQueue.Enqueue(Script);
		break;
	}

	ScriptBorder->SetVisibility(ESlateVisibility::Visible);
	UpdateScript();
}
