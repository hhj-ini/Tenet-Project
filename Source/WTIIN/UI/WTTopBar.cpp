// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTTopBar.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerState.h"
#include "Interface/WTPlayerStateInterface.h"

// 캐릭터 전역 배열을 만들기 위함
#include "Character/WTCharacterBase.h"
#include "CharacterPlayable/WTCharacterSig.h"
#include "CharacterPlayable/WTCharacterSley.h"
#include "CharacterPlayable/WTCharacterTabi.h"
#include "CharacterPlayable/WTCharacterRico.h"
#include "CharacterPlayable/WTCharacterDescent.h"
#include "CharacterPlayable/WTCharacterForce.h"
#include "CharacterPlayable/WTCharacterMad.h"

TArray<TSubclassOf<AWTCharacterBase>> CharacterClasses = {
	AWTCharacterSig::StaticClass(),   // 1번
	AWTCharacterSley::StaticClass(),   // 2번
	AWTCharacterTabi::StaticClass(),   // 3번
	AWTCharacterRico::StaticClass(),   // 4번
	AWTCharacterDescent::StaticClass(),// 5번
	AWTCharacterForce::StaticClass(),  // 6번
	AWTCharacterMad::StaticClass()     // 7번
};


void UWTTopBar::SetTimerText(FText NewText)
{
	if (TimerText)
	{
		TimerText->SetText(NewText);
	}
}

void UWTTopBar::SetTimerTextColor(FLinearColor NewColor)
{
	if (TimerText)
	{
		TimerText->SetColorAndOpacity(FSlateColor(NewColor));
	}
}

FText UWTTopBar::CreateTimerText(const float& seconds)
{
	//UE_LOG(LogTemp, Log, TEXT("%s - %f"), TEXT("CreateTimerText"), seconds);
	int32 Minutes = FMath::FloorToInt(seconds / 60);
	int32 Seconds = FMath::FloorToInt(seconds) % 60;
	FString Result = FString::Printf(TEXT("%d:%02d"), Minutes, Seconds);

	return FText::FromString(Result);
}

void UWTTopBar::SetTeamScore(uint8 InNewTeamScore, uint8 InTeamInfo)
{
	if (0 == InTeamInfo)
	{
		RedTeamScore->SetText(FText::FromString(FString::FromInt(InNewTeamScore)));
		PlayAnimation(RedTeamNewScore);
	}
	else
	{
		BlueTeamScore->SetText(FText::FromString(FString::FromInt(InNewTeamScore)));
		PlayAnimation(BlueTeamNewScore);
	}
}

void UWTTopBar::SetCharacterImage(const TMultiMap<uint8, ECharacterType> InCharTeamInfoMap)
{
	TArray<ECharacterType> RedCharacterInfoArr;	// 팀별 캐릭터 정보 저장 배열.
	TArray<ECharacterType> BlueCharacterInfoArr;	// 팀별 캐릭터 정보 저장 배열.

	for (const TPair<uint8, ECharacterType>& Pair : InCharTeamInfoMap)
	{
		if (0 == Pair.Key)
		{	// 로컬 플레이어와 같은 팀이라면 Ally 에 add
			RedCharacterInfoArr.Add(Pair.Value);
		}
		else
		{	// 로컬 플레이어와 같은 팀이 아니라면 enemy 에 add
			BlueCharacterInfoArr.Add(Pair.Value);
		}
	}
	
	TMap<ECharacterType,FString> CharTexMap = {
		TPair<ECharacterType, FString>(ECharacterType::Sig, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Sig1.Sig1'")),
		TPair<ECharacterType, FString>(ECharacterType::Sley, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Sley1.Sley1'")),
		TPair<ECharacterType, FString>(ECharacterType::Tabi, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Tabi1.Tabi1'")),
		TPair<ECharacterType, FString>(ECharacterType::Rico, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Rico1.Rico1'")),
		TPair<ECharacterType, FString>(ECharacterType::Descent, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Descent1.Descent1'")),
		TPair<ECharacterType, FString>(ECharacterType::Force, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Force1.Force1'")),
		TPair<ECharacterType, FString>(ECharacterType::Mad, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Mad1.Mad1'"))
	};

	// 모든 이미지 초기화 - 매치 메이킹 붙어서 초기 캐릭터 안정되면 삭제해도 됨

	for (auto i = 0; i < RedTeamGridPanel->GetChildrenCount(); ++i)
	{
		UWidget* Child = RedTeamGridPanel->GetChildAt(i);
		if (UImage* Image = Cast<UImage>(Child))
		{
			FSlateBrush NewBrush;
			NewBrush.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 0.0f)); // 알파값 0.0f (투명하게 설정)
			Image->SetBrush(NewBrush);
		}
	}

	for (auto i = 0; i < BlueTeamGridPanel->GetChildrenCount(); ++i)
	{
		UWidget* Child = BlueTeamGridPanel->GetChildAt(i);
		if (UImage* Image = Cast<UImage>(Child))
		{
			FSlateBrush NewBrush;
			NewBrush.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 0.0f)); // 알파값 0.0f (투명하게 설정)
			Image->SetBrush(NewBrush);
		}
	}

	// ========================================================================

	for (auto i = 0; i < RedCharacterInfoArr.Num(); ++i)
	{
		UWidget* Child = RedTeamGridPanel->GetChildAt(i);	
		ECharacterType Index = RedCharacterInfoArr[i];
		if (Index == ECharacterType::None)
		{
			continue;
		}
		if (UImage* Image = Cast<UImage>(Child))
		{
			UTexture2D* NewTexture = LoadObject<UTexture2D>(nullptr, **CharTexMap.Find(Index));

			FSlateBrush NewBrush;
			NewBrush.SetResourceObject(NewTexture);
			NewBrush.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));	// 투명화 취소
			Image->SetBrush(NewBrush);
		}
	}
	UE_LOG(LogTemp, Log, TEXT("Red Player Num : %d"), RedCharacterInfoArr.Num());
	for (auto i = 0; i < BlueCharacterInfoArr.Num(); ++i)
	{
		int32 PanelNum = BlueTeamGridPanel->GetChildrenCount() - 1;
		UWidget* Child = BlueTeamGridPanel->GetChildAt(PanelNum - i);
		ECharacterType Index = BlueCharacterInfoArr[i];
		if (Index == ECharacterType::None)
		{
			continue;
		}
		if (UImage* Image = Cast<UImage>(Child))
		{
			UTexture2D* NewTexture = LoadObject<UTexture2D>(nullptr, **CharTexMap.Find(Index));

			FSlateBrush NewBrush;
			NewBrush.SetResourceObject(NewTexture);
			NewBrush.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));	// 투명화 취소
			Image->SetBrush(NewBrush);
		}
	}
	UE_LOG(LogTemp, Log, TEXT("Blue Player Num : %d"), BlueCharacterInfoArr.Num());
}
