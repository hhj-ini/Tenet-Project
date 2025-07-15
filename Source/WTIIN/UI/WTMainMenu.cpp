// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTMainMenu.h"
#include "Components/Button.h"
#include "Actor/WTCharacterPreviewActor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Components/Image.h"
#include "WTEnum.h"

void UWTMainMenu::NativeConstruct()
{
	if (TutorialButton) TutorialButton->OnClicked.AddDynamic(this, &UWTMainMenu::OnTutorialButtonClicked);
	if (PracticeButton) PracticeButton->OnClicked.AddDynamic(this, &UWTMainMenu::OnPracticeButtonClicked);
	if (PlayButton) PlayButton->OnClicked.AddDynamic(this, &UWTMainMenu::OnPlayButtonClicked);

	InitPreviewActor();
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
		ECharacterType::Sig,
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
		// Todo : Idle 애니메이션 로드 추가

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
