// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTKillLog.h"
#include "Components/Image.h"

void UWTKillLog::SetKillTeam(bool Team)
{
	if (!KillLogImage) return;

	// Blue Team
	if (Team)
	{
		UTexture2D* BlueTeamImage = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/BlueKillLogImage.BlueKillLogImage"));
		if (BlueTeamImage)
		{
			KillLogImage->SetBrushFromTexture(BlueTeamImage);
		}
	}
	// Red Team
	else
	{
		UTexture2D* RedTeamImage = LoadObject<UTexture2D>(nullptr, TEXT("/Game/WTIIN/UI/Resource/RedKillLogImage.RedKillLogImage"));
		if (RedTeamImage)
		{
			KillLogImage->SetBrushFromTexture(RedTeamImage);
		}
	}
}

void UWTKillLog::SetKillCharacterImage(ECharacterType Character)
{
	if (!KillCharacter) return;

	KillCharacter->SetBrushFromTexture(LoadCharacterImage(Character));
}

void UWTKillLog::SetKilledCharacterImage(ECharacterType Character)
{
	if (!KilledCharacter) return;

	KilledCharacter->SetBrushFromTexture(LoadCharacterImage(Character));
}

UTexture2D* UWTKillLog::LoadCharacterImage(ECharacterType Character)
{
	FString Path;

	switch (Character)
	{
	case ECharacterType::Descent:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Descent.C_Descent");
		break;
	case ECharacterType::Rico:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Rico.C_Rico");
		break;
	case ECharacterType::Mad:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Mad.C_Mad");
		break;
	case ECharacterType::Sley:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Sley.C_Sley");
		break;
	case ECharacterType::Sig:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Sig.C_Sig");
		break;
	case ECharacterType::Tabi:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Tabi.C_Tabi");
		break;
	case ECharacterType::Force:
		Path = TEXT("/Game/WTIIN/UI/MainMenu/Characters/Circle/C_Force.C_Force");
		break;
	default: break;
	}

	if (Path.IsEmpty()) return nullptr;

	UTexture2D* LoadedTexture = LoadObject<UTexture2D>(nullptr, *Path);
	if (LoadedTexture)
	{
		return LoadedTexture;
	}

	return nullptr;
}
