// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTBattleResult.h"
#include "Components/Button.h"
#include "Actor/WTCharacterPreviewActor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/Image.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/GameplayStatics.h"
#include "WTEnum.h"

void UWTBattleResult::NativeConstruct()
{
	if (NextButton) NextButton->OnClicked.AddDynamic(this, &UWTBattleResult::OnNextButtonClicked);

	SetCharacterArray();
}

void UWTBattleResult::OnNextButtonClicked()
{
}

void UWTBattleResult::SetCharacterArray()
{
	// AllyCharacterArray - (사용자 기준) 같은 팀 3명, 1번이 항상 유저이고 2,3번은 팀원임
	// EnemyCharacterArray - (사용자 기준) 상대 팀 3명
	// AllyCharacterArray과 EnemyCharacterArray에 ECharacterType, nullptr을 삽입하도록 작성

	// 작성 필요

	// 디버깅 용도
	AllyCharacterArray.Empty();
	EnemyCharacterArray.Empty();

	AllyCharacterArray.Add(TPair<ECharacterType, AWTCharacterPreviewActor*>(ECharacterType::Descent, nullptr));
	AllyCharacterArray.Add(TPair<ECharacterType, AWTCharacterPreviewActor*>(ECharacterType::Rico, nullptr));
	AllyCharacterArray.Add(TPair<ECharacterType, AWTCharacterPreviewActor*>(ECharacterType::Mad, nullptr));

	EnemyCharacterArray.Add(TPair<ECharacterType, AWTCharacterPreviewActor*>(ECharacterType::Sley, nullptr));
	EnemyCharacterArray.Add(TPair<ECharacterType, AWTCharacterPreviewActor*>(ECharacterType::Sig, nullptr));
	EnemyCharacterArray.Add(TPair<ECharacterType, AWTCharacterPreviewActor*>(ECharacterType::Tabi, nullptr));
	//

	TArray<AActor*> FoundActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWTCharacterPreviewActor::StaticClass(), FoundActors);

	for (AActor* Actor : FoundActors)
	{
		AWTCharacterPreviewActor* PreviewActor = Cast<AWTCharacterPreviewActor>(Actor);
		if (!PreviewActor) continue;

		const FString ActorName = PreviewActor->GetName();
		if (ActorName.Contains(TEXT("Ally")))
		{
			for (int32 i = 0; i < 3; ++i)
			{
				FString IndexStr = FString::FromInt(i + 1);
				if (ActorName.Contains(IndexStr))
				{
					AllyCharacterArray[i].Value = PreviewActor;
					PreviewActor->SetPreviewCharacter(AllyCharacterArray[i].Key);
				}
			}
		}
		if (ActorName.Contains(TEXT("Enemy")))
		{
			for (int32 i = 0; i < 3; ++i)
			{
				FString IndexStr = FString::FromInt(i + 1);
				if (ActorName.Contains(IndexStr))
				{
					EnemyCharacterArray[i].Value = PreviewActor;
					PreviewActor->SetPreviewCharacter(EnemyCharacterArray[i].Key);
				}
			}
		}
	}

	MappingMaterialToImage();
}

void UWTBattleResult::MappingMaterialToImage()
{
	BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/WTIIN/MaterialLibrary/M_UI_CharacterDisplay.M_UI_CharacterDisplay"));
	
	TArray<UImage*> AllyCharacterImages = { AllyCharacter1, AllyCharacter2, AllyCharacter3 };
	if (BaseMaterial)
	{
		for (int32 i = 0; i < AllyCharacterArray.Num(); ++i)
		{
			UMaterialInstanceDynamic* DynamicMat = UMaterialInstanceDynamic::Create(BaseMaterial, this);
			if (DynamicMat)
			{
				if (AllyCharacterArray[i].Value && AllyCharacterImages[i])
				{
					UTexture* RenderTarget = Cast<UTexture>(AllyCharacterArray[i].Value->SceneCapture->TextureTarget);
					if (!RenderTarget) continue;

					DynamicMat->SetTextureParameterValue(FName("Input"), RenderTarget);
					AllyCharacterImages[i]->SetBrushFromMaterial(DynamicMat);
				}
			}
		}
	}

	TArray<UImage*> EnemyCharacterImages = { EnemyCharacter1, EnemyCharacter2, EnemyCharacter3 };
	if (BaseMaterial)
	{
		for (int32 i = 0; i < EnemyCharacterArray.Num(); ++i)
		{
			UMaterialInstanceDynamic* DynamicMat = UMaterialInstanceDynamic::Create(BaseMaterial, this);
			if (DynamicMat)
			{
				if (EnemyCharacterArray[i].Value && EnemyCharacterImages[i])
				{
					UTexture* RenderTarget = Cast<UTexture>(EnemyCharacterArray[i].Value->SceneCapture->TextureTarget);
					if (!RenderTarget) continue;

					DynamicMat->SetTextureParameterValue(FName("Input"), RenderTarget);
					EnemyCharacterImages[i]->SetBrushFromMaterial(DynamicMat);
				}
			}
		}
	}
}
