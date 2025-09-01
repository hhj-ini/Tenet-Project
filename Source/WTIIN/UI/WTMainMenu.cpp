// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTMainMenu.h"
#include "Components/Button.h"
#include "Actor/WTCharacterPreviewActor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Game/WTPlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "WTEnum.h"
#include "Player/WTMainMenuController.h"
#include "WTInput.h"
#include "GameData/WTSaveInfo.h"

TArray<FText> UWTMainMenu::GetScriptsForType(ECharacterType CharacterType)
{
	TArray<FText> Scripts;

	switch (CharacterType)
	{
	case ECharacterType::Descent:
		Scripts.Add(FText::FromString(TEXT("오늘 하루는 어떠신가요?")));
		Scripts.Add(FText::FromString(TEXT("저... 달리기 시합에서 가속 버프로\n1등 한 건... 비밀이에요!")));
		break;

	case ECharacterType::Rico:
		Scripts.Add(FText::FromString(TEXT("시간 역행은 우리 엄마한테\n물려받은 능력이야.")));
		Scripts.Add(FText::FromString(TEXT("시간을 되돌릴 때는\n주변의 블록을 항상 조심해!")));
		break; 

	case ECharacterType::Mad:
		Scripts.Add(FText::FromString(TEXT("흥미롭군... 너를 샘플로 써도 될까?\n아주 잠깐이면 돼.")));
		Scripts.Add(FText::FromString(TEXT("두려워할 것 없어.\n그저 진화의 과정일 뿐이니까.\n크크크...")));
		break; 

	case ECharacterType::Sley:
		Scripts.Add(FText::FromString(TEXT("점심... 뭐 먹을 거에요? 배고파요...")));
		Scripts.Add(FText::FromString(TEXT("리코가... 혼냈어요. 바위 던지지 말래요...")));
		break; 

	case ECharacterType::Tabi:
		Scripts.Add(FText::FromString(TEXT("음... 너는 혹시 디센트가\n뭐 좋아하는지 아냐?\n그냥 궁금해서!")));
		Scripts.Add(FText::FromString(TEXT("야, 빨리 싸우러 가자!\n오늘 에너지 최고야!")));
		break; 

	case ECharacterType::Force:
		Scripts.Add(FText::FromString(TEXT("내 임무? 세상엔 모르는게\n더 좋은 일도 있네.")));
		Scripts.Add(FText::FromString(TEXT("이 선글라스는 업무 필수품일세.\n농담이 아니야.")));
		break;

	default:
		break;
	}

	return Scripts;
}

void UWTMainMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (TutorialButton) TutorialButton->OnClicked.AddDynamic(this, &UWTMainMenu::OnTutorialButtonClicked);
	if (PracticeButton) PracticeButton->OnClicked.AddDynamic(this, &UWTMainMenu::OnPracticeButtonClicked);
	if (TextBoxButton) TextBoxButton->OnClicked.AddDynamic(this, &UWTMainMenu::OnTextBoxButtonClicked);
	if (PlayButton) PlayButton->OnPressed.AddDynamic(this, &UWTMainMenu::OnPlayButtonClicked);
	if (NicknameEditButton) NicknameEditButton->OnPressed.AddDynamic(this, &UWTMainMenu::OnNicknameEditButtonClicked);

	InputWidgetClass = StaticLoadClass(UWTInput::StaticClass(), nullptr, TEXT("/Game/WTIIN/UI/WBP_Input.WBP_Input_C"));

	InitPreviewActor();
	SetScriptText();
}

void UWTMainMenu::OnTutorialButtonClicked()
{
	PlaySelectLevelSound();
	LevelPath = FName(TEXT("/Game/WTIIN/Level/Maps/Tutorial"));

	if (LevelPath.IsValid())
	{
		if (UWorld* World = GetWorld())
		{
			UGameplayStatics::OpenLevel(World, LevelPath, true);
		}
		RemoveFromParent();
	}
}

void UWTMainMenu::OnPracticeButtonClicked()
{
	RemoveFromParent();

	//PlaySelectLevelSound();
	//LevelPath = FName(TEXT("/Game/WTIIN/Level/Maps/Practice"));

	//if (LevelPath.IsValid())
	//{
	//	if (UWorld* World = GetWorld())
	//	{
	//		UGameplayStatics::OpenLevel(World, LevelPath, true);
	//	}
	//	RemoveFromParent();
	//}
}

void UWTMainMenu::OnPlayButtonClicked()
{
	PlaySelectLevelSound();
	// 여기서 플레이어 컨트롤러 접근해서 매칭 대기 위젯 생성
	AWTMainMenuController* MainMenuPC = Cast<AWTMainMenuController>(GetOwningPlayer());
	if (MainMenuPC)
	{
		MainMenuPC->CreateMatchingWidget();
	}
}

void UWTMainMenu::OnTextBoxButtonClicked()
{
	// 랜덤 캐릭터 세팅
	//PreviewActor->SetPreviewCharacter(GetRandomCharacterType());
	//PreviewActor->SetIdle();

	// 필요하다면 Idle 애니메이션은 재생해주고
	//if (PreviewActor)
	//{
	//	PreviewActor->SetIdle();
	//}

	SetScriptText();
	PlayNextScriptSound();
}

void UWTMainMenu::OnNicknameEditButtonClicked()
{
	if (!InputWidgetClass) return;

	InputWidget = CreateWidget<UWTInput>(this, InputWidgetClass);
	if (InputWidget)
	{
		InputWidget->OnInputWidgetRemoved.AddDynamic(this, &UWTMainMenu::OnInputWidgetClosed);
		InputWidget->AddToViewport();
	}
	PlaySelectLevelSound();
}

void UWTMainMenu::OnInputWidgetClosed()
{
	UpdatePlayerName();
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
	// 이전 액터가 남아 있으면 파괴
	if (PreviewActor && PreviewActor->IsValidLowLevel())
	{
		PreviewActor->Destroy();
		PreviewActor = nullptr;
	}

	FVector Location = FVector(300.f, 0.f, 0.f);
	FRotator Rotation = FRotator(0.f, 180.f, 0.f);

	PreviewActor = GetWorld()->SpawnActor<AWTCharacterPreviewActor>(AWTCharacterPreviewActor::StaticClass(), Location, Rotation);
	if (PreviewActor)
	{
		PreviewActor->SetPreviewCharacter(GetRandomCharacterType());
		PreviewActor->SetIdle();

		// 새로 스폰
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
	if (!ScriptText || !PreviewActor) return;

	// 1) 해당 캐릭터의 모든 스크립트 가져오기
	const TArray<FText> Scripts = GetScriptsForType(PreviewActor->MyCharacterType);
	const int32 NumScripts = Scripts.Num();
	if (NumScripts == 0) return;

	// 2) 현재 텍스트
	const FText Current = ScriptText->GetText();

	// 3) 랜덤 뽑되, 두 개 이상일 때만 현재와 같으면 다시 뽑기
	FText NewScript = Scripts[0];
	if (NumScripts > 1)
	{
		do
		{
			const int32 Index = FMath::RandRange(0, NumScripts - 1);
			NewScript = Scripts[Index];
		} while (NewScript.EqualTo(Current));
	}
	// NumScripts == 1 이면 그냥 Scripts[0] 사용

	// 4) 텍스트 적용
	ScriptText->SetText(NewScript);
	if (CharacterNameText) CharacterNameText->SetText(GetCharacterName());
}

void UWTMainMenu::SetPlayerName(FText Name)
{
	PlayerNameText->SetText(Name);
}

void UWTMainMenu::UpdatePlayerName()
{
	//APlayerController* PC = GetOwningPlayer();
	//if (!PC) return;

	//AWTPlayerState* WTPS = Cast<AWTPlayerState>(PC->PlayerState);
	//if (WTPS)
	//{
	//	PlayerNameText->SetText(FText::FromString(WTPS->GetPlayerName()));
	//	UE_LOG(LogTemp, Warning, TEXT("PlayerNameSet: %s"), *WTPS->GetPlayerName());
	//}
	//else
	//{
	//	UE_LOG(LogTemp, Warning, TEXT("Invalid WTPlayerState"));
	//}

	APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!PC->IsLocalController())
	{	// 다른 플레이어의 닉네임은 건드리지 않도록 함. 
		return;
	}

	if (UGameplayStatics::DoesSaveGameExist(TEXT("WTLocalSave"), 0))
	{
		USaveGame* LoadedGame = UGameplayStatics::LoadGameFromSlot(TEXT("WTLocalSave"), 0);

		UWTSaveInfo* WTSave = Cast<UWTSaveInfo>(LoadedGame);
		if (WTSave)
		{
			PlayerNameText->SetText(FText::FromString(WTSave->PlayerName));
		}
	}
}

FText UWTMainMenu::GetRandomScript(ECharacterType CharacterType)
{
	TArray<FText> Scripts = GetScriptsForType(CharacterType);
	if (Scripts.Num() > 0)
	{
		int32 Index = FMath::RandRange(0, Scripts.Num() - 1);
		return Scripts[Index];
	}
	return FText::FromString(TEXT("Error"));
}

FText UWTMainMenu::GetCharacterName()
{
	FString Name;

	switch (PreviewActor->MyCharacterType)
	{
	case ECharacterType::Descent:
		Name = TEXT("디센트");
		break;

	case ECharacterType::Rico:
		Name = TEXT("리코");
		break;

	case ECharacterType::Mad:
		Name = TEXT("매드");
		break;

	case ECharacterType::Sley:
		Name = TEXT("슬리");
		break;

	case ECharacterType::Tabi:
		Name = TEXT("타비");
		break;

	case ECharacterType::Force:
		Name = TEXT("포스");
		break;

	default:
		break;
	}

	return FText::FromString(Name);
}

void UWTMainMenu::OnFadeOutWidgetFinished()
{
	if (LevelPath.IsValid())
	{
		if (UWorld* World = GetWorld())
		{
			UGameplayStatics::OpenLevel(World, LevelPath, true);
		}
		RemoveFromParent();
	}
}
