// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTMainMenu.h"
#include "Components/Button.h"
#include "Actor/WTCharacterPreviewActor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "WTEnum.h"

void UWTMainMenu::NativeConstruct()
{
	if (TutorialButton) TutorialButton->OnClicked.AddDynamic(this, &UWTMainMenu::OnTutorialButtonClicked);
	if (PracticeButton) PracticeButton->OnClicked.AddDynamic(this, &UWTMainMenu::OnPracticeButtonClicked);
	if (PlayButton) PlayButton->OnClicked.AddDynamic(this, &UWTMainMenu::OnPlayButtonClicked);

	InitPreviewActor();
	SetScriptText();
}

void UWTMainMenu::OnTutorialButtonClicked()
{
}

void UWTMainMenu::OnPracticeButtonClicked()
{
}

void UWTMainMenu::OnPlayButtonClicked()
{
	RemoveFromParent();
}

ECharacterType UWTMainMenu::GetRandomCharacterType()
{
	TArray<ECharacterType> CharacterTypes = {
		ECharacterType::Descent,
		ECharacterType::Rico,
		ECharacterType::Mad,
		ECharacterType::Sley,
		ECharacterType::Tabi,
		ECharacterType::Force
	};

	int32 Index = FMath::RandRange(0, CharacterTypes.Num() - 1);
	return CharacterTypes[Index];
}

void UWTMainMenu::InitPreviewActor()
{ 
	FVector Location = FVector(300.f, 0.f, 0.f);
	FRotator Rotation = FRotator(0.f, 0.f, 180.f);

	PreviewActor = GetWorld()->SpawnActor<AWTCharacterPreviewActor>(AWTCharacterPreviewActor::StaticClass(), Location, Rotation);
	if (PreviewActor)
	{
		PreviewActor->SetPreviewCharacter(GetRandomCharacterType());
		PreviewActor->SetIdle();

		UTextureRenderTarget2D* RT = LoadObject<UTextureRenderTarget2D>(nullptr, TEXT("/Game/WTIIN/Level/MainMenu/RT_MainMenu.RT_MainMenu"));
		if (!RT) return;

		// 렌더 타겟 설정
		PreviewActor->SceneCapture->TextureTarget = RT;
		PreviewActor->RenderTarget = RT;

		UMaterialInterface* BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/WTIIN/MaterialLibrary/M_UI_CharacterDisplay.M_UI_CharacterDisplay"));
		if (!BaseMaterial) return;

		UMaterialInstanceDynamic* DynamicMat = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		if (!DynamicMat) return;

		UTexture* RTTexture = Cast<UTexture>(RT);
		if (!RTTexture) return; 
		
		DynamicMat->SetTextureParameterValue(FName("Input"), RTTexture);
		CharacterImage->SetBrushFromMaterial(DynamicMat);
		UE_LOG(LogTemp, Warning, TEXT("InitPreviewActor Complete -- WTMainMenu"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to spawn preview actor -- WTMainMenu"));
	}
}

void UWTMainMenu::SetScriptText()
{
	ScriptText->SetText(GetRandomScript(PreviewActor->MyCharacterType));
}

FText UWTMainMenu::GetRandomScript(ECharacterType CharacterType)
{
	TArray<FText> Scripts;

	switch (CharacterType)
	{
	case ECharacterType::Descent:
		Scripts.Add(FText::FromString(TEXT("")));
		Scripts.Add(FText::FromString(TEXT("")));
		break;

	case ECharacterType::Rico:
		Scripts.Add(FText::FromString(TEXT("시간 역행은 우리 엄마한테 물려받은 능력이야.")));
		Scripts.Add(FText::FromString(TEXT("시간을 되돌릴 때는 주변의 블록을 항상 조심해!")));
		break;

	case ECharacterType::Mad:
		Scripts.Add(FText::FromString(TEXT("")));
		Scripts.Add(FText::FromString(TEXT("")));
		break;

	case ECharacterType::Sley:
		Scripts.Add(FText::FromString(TEXT("")));
		Scripts.Add(FText::FromString(TEXT("")));
		break;

	case ECharacterType::Tabi:
		Scripts.Add(FText::FromString(TEXT("점심... 뭐 먹을 거에요? 배고파요...")));
		Scripts.Add(FText::FromString(TEXT("")));
		break;

	case ECharacterType::Force:
		Scripts.Add(FText::FromString(TEXT("")));
		Scripts.Add(FText::FromString(TEXT("")));
		break;

	default:
		break;
	}
}
