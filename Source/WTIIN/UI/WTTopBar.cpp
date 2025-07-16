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

void UWTTopBar::SetCharacterImage(const TMultiMap<uint8, TPair<ECharacterType, FString>> InCharTeamInfoMap)
{
	TArray<TPair<ECharacterType, FString>> RedCharacterInfoArr;	// 팀별 캐릭터 정보 저장 배열.
	TArray<TPair<ECharacterType, FString>> BlueCharacterInfoArr;	// 팀별 캐릭터 정보 저장 배열.

	if (RedNicknameArr.IsEmpty())
	{
		RedNicknameArr.Add(RedNickname1);
		RedNicknameArr.Add(RedNickname2);
		RedNicknameArr.Add(RedNickname3);
	}
	if (BlueNicknameArr.IsEmpty())
	{
		BlueNicknameArr.Add(BlueNickname3);
		BlueNicknameArr.Add(BlueNickname2);
		BlueNicknameArr.Add(BlueNickname1);
	}

	if (RedTeamImageArray.IsEmpty())
	{
		RedTeamImageArray.Add(RedPlayer1);
		RedTeamImageArray.Add(RedPlayer2);
		RedTeamImageArray.Add(RedPlayer3);
	}
	if (BlueTeamImageArray.IsEmpty())
	{
		BlueTeamImageArray.Add(BluePlayer3);
		BlueTeamImageArray.Add(BluePlayer2);
		BlueTeamImageArray.Add(BluePlayer1);
	}

	for (const TPair<uint8, TPair<ECharacterType, FString>>& Pair : InCharTeamInfoMap)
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
		TPair<ECharacterType, FString>(ECharacterType::Sig, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/sig_original.sig_original'")),
		TPair<ECharacterType, FString>(ECharacterType::Sley, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/Sley_Flip.Sley_Flip'")),
		TPair<ECharacterType, FString>(ECharacterType::Tabi, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/tabi_original.tabi_original'")),
		TPair<ECharacterType, FString>(ECharacterType::Rico, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/rico_original.rico_original'")),
		TPair<ECharacterType, FString>(ECharacterType::Descent, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/descent_original.descent_original'")),
		TPair<ECharacterType, FString>(ECharacterType::Force, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/Force_Flip.Force_Flip'")),
		TPair<ECharacterType, FString>(ECharacterType::Mad, TEXT("/Script/Engine.Texture2D'/Game/WTIIN/UI/Resource/CharacterSelectButton/OverlayNormal/mad_original.mad_original'"))
	};

	// 모든 이미지 초기화 - 매치 메이킹 붙어서 초기 캐릭터 안정되면 삭제해도 됨

	for (UImage* Image : RedTeamImageArray)
	{
		FSlateBrush NewBrush;
		NewBrush.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 0.0f)); // 알파값 0.0f (투명하게 설정)
		Image->SetBrush(NewBrush);
	}

	for (UImage* Image : BlueTeamImageArray)
	{
		FSlateBrush NewBrush;
		NewBrush.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 0.0f)); // 알파값 0.0f (투명하게 설정)
		Image->SetBrush(NewBrush);
	}


	// ========================================================================

	for (auto i = 0; i < RedCharacterInfoArr.Num(); ++i)
	{
		ECharacterType Index = RedCharacterInfoArr[i].Key;
		if (Index == ECharacterType::None)
		{
			continue;
		}

		if (RedTeamImageArray.Num() - 1 < i)
		{
			continue;
		}

		if (UImage* Image = RedTeamImageArray[i])
		{
			UTexture2D* NewTexture = LoadObject<UTexture2D>(nullptr, **CharTexMap.Find(Index));

			FSlateBrush NewBrush;
			NewBrush.SetResourceObject(NewTexture);
			NewBrush.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));	// 투명화 취소
			Image->SetBrush(NewBrush);
		}

		if (UTextBlock* Text = RedNicknameArr[i])
		{
			Text->SetText(FText::FromString(RedCharacterInfoArr[i].Value));
		}
	}

	for (auto i = 0; i < BlueCharacterInfoArr.Num(); ++i)
	{
		ECharacterType Index = BlueCharacterInfoArr[i].Key;
		if (Index == ECharacterType::None)
		{
			continue;
		}

		if (BlueTeamImageArray.Num() - 1 < i)
		{
			continue;
		}

		if (UImage* Image = BlueTeamImageArray[i])
		{
			UTexture2D* NewTexture = LoadObject<UTexture2D>(nullptr, **CharTexMap.Find(Index));

			FSlateBrush NewBrush;
			NewBrush.SetResourceObject(NewTexture);
			NewBrush.TintColor = FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, 1.0f));	// 투명화 취소
			Image->SetBrush(NewBrush);
		}

		if (UTextBlock* Text = BlueNicknameArr[i])
		{
			Text->SetText(FText::FromString(BlueCharacterInfoArr[i].Value));
		}
	}
}
