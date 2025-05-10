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

	TArray<uint8> RedCharacterInfoArr;	// 팀별 캐릭터 정보 저장 배열.
	TArray<uint8> BlueCharacterInfoArr;	// 팀별 캐릭터 정보 저장 배열.

	//UE_LOG(LogTemp, Log, TEXT("CharacterArr Num: %d"), CharacterArr.Num());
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
					if (WTPS->GetTeam() == false)	// red team
					{
						RedCharacterInfoArr.Push(i);
					}
					else
					{
						BlueCharacterInfoArr.Push(i);
					}
				}
				break;
			}
		}
	}

	TArray<FString> CharTexArr = {
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Sig1.Sig1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Sley1.Sley1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Tabi1.Tabi1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Rico1.Rico1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Descent1.Descent1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Force1.Force1'"),
		TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/MainMenu/Characters/Mad1.Mad1'")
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
		uint8 Index = RedCharacterInfoArr[i];
		if (UImage* Image = Cast<UImage>(Child))
		{
			UTexture2D* NewTexture = LoadObject<UTexture2D>(nullptr, *CharTexArr[Index]);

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
		uint8 Index = BlueCharacterInfoArr[i];	
		if (UImage* Image = Cast<UImage>(Child))
		{
			UTexture2D* NewTexture = LoadObject<UTexture2D>(nullptr, *CharTexArr[Index]);

			FSlateBrush NewBrush;
			NewBrush.SetResourceObject(NewTexture);
			NewBrush.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));	// 투명화 취소
			Image->SetBrush(NewBrush);
		}
	}
	UE_LOG(LogTemp, Log, TEXT("Blue Player Num : %d"), BlueCharacterInfoArr.Num());
	
}
