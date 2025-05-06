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

void UWTTopBar::SetTeamScore(uint8 RedTeamScoreNum, uint8 BlueTeamScoreNum)
{
	RedTeamScore->SetText(FText::FromString(FString::FromInt(RedTeamScoreNum)));
	BlueTeamScore->SetText(FText::FromString(FString::FromInt(BlueTeamScoreNum)));
}

void UWTTopBar::SetCharacterImage()
{
	// 모든 캐릭터의 정보를 받아서 변경. 
	// 사용한 캐릭터는 플레이어 컨트롤러에 정보 저장되어 있음. 
	
	// 연산 비용이 크기 때문에 게임 시작 전 1번만 수행.
	// 네트워크 비용보다 클라이언트 연산을 쓰겠다는 마인드임
	
	TArray<AActor*> CharacterArr;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ACharacter::StaticClass(), CharacterArr);

	TArray<uint8> CharacterInfoArr;	// 최상위 비트 : 팀정보 저장. 나머지 비트 : 캐릭터 정보 저장
	UE_LOG(LogTemp, Log, TEXT("CharacterArr Num: %d"), CharacterArr.Num());
	for (AActor* Character : CharacterArr)
	{
		for (int i = 0; i < CharacterClasses.Num(); ++i)
		{
			if (Character->IsA(CharacterClasses[i]))	// 캐릭터가 해당 클래스라면 if 문 통과
			{
				AWTCharacterBase* WTChar = Cast<AWTCharacterBase>(Character);
				IWTPlayerStateInterface* WTPS = Cast<IWTPlayerStateInterface>(WTChar->GetPlayerState());
				if (WTPS)
				{
					uint8 NewInfo = 0b0000'0000;
					if (WTPS->GetTeam() == false)	// red team
					{
						NewInfo = NewInfo | 0b1000'0000;
					}
					else
					{
						NewInfo = NewInfo | 0b0000'0000;
					}
					NewInfo += i;
					CharacterInfoArr.Push(NewInfo);
					break;
				}
			}
		}
	}
	
	if (CharacterInfoArr.Num() == 0)
	{
		return;
	}
	CharacterInfoArr.Sort();	// 모든 캐릭터의 정보를 정렬하면 최상위 비트가 0인 red가 낮은 index 를 갖게됨. 

	TArray<FString> CharTexArr = {
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Sig1.Sig1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Sley1.Sley1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Tabi1.Tabi1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Rico1.Rico1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Descent1.Descent1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Force1.Force1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Mad1.Mad1'")
	};

	// 팀별 이미지 ui 에 각 캐릭터 매칭 필요.

	for (auto i = 0; i < RedTeamGridPanel->GetChildrenCount(); ++i)
	{
		if (CharacterInfoArr.Num() <= i)
		{
			break;
		}
		UWidget* Child = RedTeamGridPanel->GetChildAt(i);
		uint8 index = CharacterInfoArr[i] & 0b0111'1111;	// 팀정보를 제외. 나머지 비트는 1과 and 연산으로 정보 유지하도록 함
		if (UImage* Image = Cast<UImage>(Child))
		{
			UTexture2D* NewTexture = LoadObject<UTexture2D>(nullptr, *CharTexArr[index]);

			FSlateBrush NewBrush;
			NewBrush.SetResourceObject(NewTexture);
			Image->SetBrush(NewBrush);
		}
	}

	for (auto i = 0; i < BlueTeamGridPanel->GetChildrenCount(); ++i)
	{
		if (CharacterInfoArr.Num() <= i+3)
		{
			break;
		}
		UWidget* Child = BlueTeamGridPanel->GetChildAt(i + 3);
		uint8 index = CharacterInfoArr[i + 3] & 0b0111'1111;	// 팀정보를 제외. 나머지 비트는 1과 and 연산으로 정보 유지하도록 함
		if (UImage* Image = Cast<UImage>(Child))
		{
			UTexture2D* NewTexture = LoadObject<UTexture2D>(nullptr, *CharTexArr[index]);

			FSlateBrush NewBrush;
			NewBrush.SetResourceObject(NewTexture);
			Image->SetBrush(NewBrush);
		}
	}

	UE_LOG(LogTemp, Log, TEXT("SetCharacterImage()"));
}
