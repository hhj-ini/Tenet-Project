// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTBattleResult.h"
#include "Components/Button.h"
#include "Actor/WTCharacterPreviewActor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/Image.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/GameplayStatics.h"
#include "WTEnum.h"
DEFINE_LOG_CATEGORY_STATIC(LogWTBattleResult, Log, All);

void UWTBattleResult::NativeConstruct()
{
	if (NextButton) NextButton->OnClicked.AddDynamic(this, &UWTBattleResult::OnNextButtonClicked);
	if (ReplayButton) ReplayButton->OnClicked.AddDynamic(this, &UWTBattleResult::OnReplayButtonClicked);

	SetCharacterArray();
}

void UWTBattleResult::OnNextButtonClicked()
{
	if (ToNext) PlayAnimation(ToNext);
	if (ReplayButton) ReplayButton->SetVisibility(ESlateVisibility::Visible);
	if (ImageScoreboard) ImageScoreboard->SetVisibility(ESlateVisibility::Visible);
}

void UWTBattleResult::OnReplayButtonClicked()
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
	UE_LOG(LogWTBattleResult, Log, TEXT("AWTCharacterPreviewActor 검색됨: %d개"), FoundActors.Num());

	for (AActor* Actor : FoundActors)
	{
		AWTCharacterPreviewActor* PreviewActor = Cast<AWTCharacterPreviewActor>(Actor);
		if (!PreviewActor) continue;

		const FString ActorName = PreviewActor->GetName();

		for (int32 Index = 0; Index < 6; ++Index)
		{
			const FString Suffix = FString::Printf(TEXT("%d"), Index);
			if (ActorName.EndsWith(Suffix))
			{
				if (Index < 3)
				{
					AllyCharacterArray[Index].Value = PreviewActor;
					PreviewActor->SetPreviewCharacter(AllyCharacterArray[Index].Key);
					// PreviewActor->SetBattleResult(true);
					UE_LOG(LogWTBattleResult, Log, TEXT("AllyCharacterArray[%d] ← %s"), Index, *ActorName);
				}
				else
				{
					int32 EnemyIndex = Index - 3;
					EnemyCharacterArray[EnemyIndex].Value = PreviewActor;
					PreviewActor->SetPreviewCharacter(EnemyCharacterArray[EnemyIndex].Key);
					// PreviewActor->SetBattleResult(true);
					UE_LOG(LogWTBattleResult, Log, TEXT("EnemyCharacterArray[%d] ← %s"), EnemyIndex, *ActorName);
				}
				break;
			}
		}
	}

	// AllyCharacterArray 출력
	for (int32 i = 0; i < AllyCharacterArray.Num(); ++i)
	{
		if (AllyCharacterArray[i].Value)
		{
			UE_LOG(LogWTBattleResult, Log,
				TEXT("AllyCharacterArray[%d]: Type = %d, Actor = %s"),
				i,
				static_cast<uint8>(AllyCharacterArray[i].Key),
				*AllyCharacterArray[i].Value->GetName());
		}
		else
		{
			UE_LOG(LogWTBattleResult, Warning,
				TEXT("AllyCharacterArray[%d]: Type = %d, Actor = nullptr"),
				i,
				static_cast<uint8>(AllyCharacterArray[i].Key));
		}
	}

	// EnemyCharacterArray 출력
	for (int32 i = 0; i < EnemyCharacterArray.Num(); ++i)
	{
		if (EnemyCharacterArray[i].Value)
		{
			UE_LOG(LogWTBattleResult, Log,
				TEXT("EnemyCharacterArray[%d]: Type = %d, Actor = %s"),
				i,
				static_cast<uint8>(EnemyCharacterArray[i].Key),
				*EnemyCharacterArray[i].Value->GetName());
		}
		else
		{
			UE_LOG(LogWTBattleResult, Warning,
				TEXT("EnemyCharacterArray[%d]: Type = %d, Actor = nullptr"),
				i,
				static_cast<uint8>(EnemyCharacterArray[i].Key));
		}
	}

	for (int32 i = 0; i < AllyCharacterArray.Num(); ++i)
	{
		if (AllyCharacterArray[i].Value)
		{
			UTextureRenderTarget2D* Target = AllyCharacterArray[i].Value->SceneCapture->TextureTarget;
			UE_LOG(LogWTBattleResult, Warning, TEXT("Ally[%d] RenderTarget: %p"), i, Target);
		}
	}

	for (int32 i = 0; i < EnemyCharacterArray.Num(); ++i)
	{
		if (EnemyCharacterArray[i].Value)
		{
			UTextureRenderTarget2D* Target = EnemyCharacterArray[i].Value->SceneCapture->TextureTarget;
			UE_LOG(LogWTBattleResult, Warning, TEXT("Enemy[%d] RenderTarget: %p"), i, Target);
		}
	}

	MappingMaterialToImage();

	SetBattleResult(false);
}

void UWTBattleResult::SetBattleResult(bool Result)
{
	FString BackgroundPath, BannerPath, TextPath;
	if (Result)
	{
		// 승리했을 때
		BackgroundPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/WinBackground.WinBackground");
		BannerPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/WinBanner.WinBanner");
		TextPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/WinText.WinText");
	}
	else
	{
		// 패배했을 때
		BackgroundPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/DefeatBackground.DefeatBackground");
		BannerPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/DefeatBanner.DefeatBanner");
		TextPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/DefeatText.DefeatText");
	}

	// 배경 이미지
	UTexture2D* Background = LoadObject<UTexture2D>(nullptr, *BackgroundPath);
	if (Background)
	{
		FSlateBrush Brush;
		Brush.SetResourceObject(Background);
		ImageBackground->SetBrush(Brush);
	}

	// 배너 이미지
	UTexture2D* Banner = LoadObject<UTexture2D>(nullptr, *BannerPath);
	if (Banner)
	{
		FSlateBrush Brush;
		Brush.SetResourceObject(Banner);
		ImageBanner->SetBrush(Brush);
	}
	
	UTexture2D* ResultText = LoadObject<UTexture2D>(nullptr, *TextPath);
	if (ResultText)
	{
		FSlateBrush Brush;
		Brush.SetResourceObject(ResultText);
		ImageResultText->SetBrush(Brush);
	}

	// 캐릭터 모션
	for (TPair<ECharacterType, AWTCharacterPreviewActor*>& Pair : AllyCharacterArray)
	{
		AWTCharacterPreviewActor* PreviewActor = Pair.Value;
		if (PreviewActor)
		{
			PreviewActor->SetBattleResult(Result);
		}
	}
	for (TPair<ECharacterType, AWTCharacterPreviewActor*>& Pair : EnemyCharacterArray)
	{
		AWTCharacterPreviewActor* PreviewActor = Pair.Value;
		if (PreviewActor)
		{
			PreviewActor->SetBattleResult(!Result);
		}
	}
}

void UWTBattleResult::MappingMaterialToImage()
{
	BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/WTIIN/MaterialLibrary/M_UI_CharacterDisplay.M_UI_CharacterDisplay"));

	TArray<UImage*> AllyCharacterImages = { AllyCharacter1, AllyCharacter2, AllyCharacter3 };
	if (BaseMaterial)
	{
		for (int32 i = 0; i < AllyCharacterArray.Num(); ++i)
		{
			if (!AllyCharacterImages.IsValidIndex(i))
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("AllyCharacterImages 인덱스 %d 유효하지 않음"), i);
				continue;
			}

			if (!AllyCharacterImages[i])
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("AllyCharacterImages[%d] 포인터가 nullptr"), i);
				continue;
			}

			if (!AllyCharacterArray[i].Value)
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("AllyCharacterArray[%d] 값이 nullptr"), i);
				continue;
			}

			UTexture* RenderTarget = Cast<UTexture>(AllyCharacterArray[i].Value->SceneCapture->TextureTarget);
			if (!RenderTarget)
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("AllyCharacterArray[%d] RenderTarget이 nullptr"), i);
				continue;
			}

			UMaterialInstanceDynamic* DynamicMat = UMaterialInstanceDynamic::Create(BaseMaterial, this);
			if (!DynamicMat)
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("AllyCharacterArray[%d] DynamicMaterial 생성 실패"), i);
				continue;
			}

			DynamicMat->SetTextureParameterValue(FName("Input"), RenderTarget);
			AllyCharacterImages[i]->SetBrushFromMaterial(DynamicMat);

			UE_LOG(LogWTBattleResult, Log, TEXT("AllyCharacterImages[%d]에 머티리얼 적용 완료"), i);
		}
	}

	TArray<UImage*> EnemyCharacterImages = { EnemyCharacter1, EnemyCharacter2, EnemyCharacter3 };
	if (BaseMaterial)
	{
		for (int32 i = 0; i < EnemyCharacterArray.Num(); ++i)
		{
			if (!EnemyCharacterImages.IsValidIndex(i))
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("EnemyCharacterImages 인덱스 %d 유효하지 않음"), i);
				continue;
			}

			if (!EnemyCharacterImages[i])
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("EnemyCharacterImages[%d] 포인터가 nullptr"), i);
				continue;
			}

			if (!EnemyCharacterArray[i].Value)
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("EnemyCharacterArray[%d] 값이 nullptr"), i);
				continue;
			}

			UTexture* RenderTarget = Cast<UTexture>(EnemyCharacterArray[i].Value->SceneCapture->TextureTarget);
			if (!RenderTarget)
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("EnemyCharacterArray[%d] RenderTarget이 nullptr"), i);
				continue;
			}

			UMaterialInstanceDynamic* DynamicMat = UMaterialInstanceDynamic::Create(BaseMaterial, this);
			if (!DynamicMat)
			{
				UE_LOG(LogWTBattleResult, Warning, TEXT("EnemyCharacterArray[%d] DynamicMaterial 생성 실패"), i);
				continue;
			}

			DynamicMat->SetTextureParameterValue(FName("Input"), RenderTarget);
			EnemyCharacterImages[i]->SetBrushFromMaterial(DynamicMat);

			UE_LOG(LogWTBattleResult, Log, TEXT("EnemyCharacterImages[%d]에 머티리얼 적용 완료"), i);
		}
	}
}
