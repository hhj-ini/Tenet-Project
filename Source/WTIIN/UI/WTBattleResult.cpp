// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/WTBattleResult.h"
#include "Components/Button.h"
#include "Actor/WTCharacterPreviewActor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Kismet/GameplayStatics.h"
#include "WTEnum.h"
#include "WTIIN.h"
#include "Game/WTPlayerState.h"
#include "UI/WTLoadingBeforeIngame.h"
#include "Components/HorizontalBox.h"
#include "Components/CanvasPanel.h"
#include "Actor/WTBGMManager.h"
#include "EngineUtils.h"	// Ranged - for 사용


DEFINE_LOG_CATEGORY_STATIC(LogWTBattleResult, Log, All);

void UWTBattleResult::NativeConstruct()
{
	if (NextButton) NextButton->OnClicked.AddDynamic(this, &UWTBattleResult::OnNextButtonClicked);
	if (ReplayButton) ReplayButton->OnClicked.AddDynamic(this, &UWTBattleResult::OnReplayButtonClicked);

	AllyCharacterImages.Empty();
	AllyCharacterImages.Add(AllyCharacter1);
	AllyCharacterImages.Add(AllyCharacter2);
	AllyCharacterImages.Add(AllyCharacter3);

	EnemyCharacterImages.Empty();
	EnemyCharacterImages.Add(EnemyCharacter1);
	EnemyCharacterImages.Add(EnemyCharacter2);
	EnemyCharacterImages.Add(EnemyCharacter3);

	AllyRTPaths.Empty();
	AllyRTPaths.Add(TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Ally1.RT_Ally1"));
	AllyRTPaths.Add(TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Ally2.RT_Ally2"));
	AllyRTPaths.Add(TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Ally3.RT_Ally3"));

	EnemyRTPaths.Empty();
	EnemyRTPaths.Add(TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Enemy1.RT_Enemy1"));
	EnemyRTPaths.Add(TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Enemy2.RT_Enemy2"));
	EnemyRTPaths.Add(TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Enemy3.RT_Enemy3"));

	AllyResultArr.Add(AllyPlayer1);
	AllyResultArr.Add(AllyPlayer2);

	EnemyResultArr.Add(EnemyPlayer1);
	EnemyResultArr.Add(EnemyPlayer2);
	EnemyResultArr.Add(EnemyPlayer3);

	AllyNicknameArr.Add(AllyNicknameText1);
	AllyNicknameArr.Add(AllyNicknameText2);

	EnemyNicknameArr.Add(EnemyNicknameText1);
	EnemyNicknameArr.Add(EnemyNicknameText2);
	EnemyNicknameArr.Add(EnemyNicknameText3);

	UE_LOG(LogWTOrderCheck, Log, TEXT("%s - %d, %d"), Log_GetFuncName, AllyRTPaths.Num(), EnemyRTPaths.Num());
}

void UWTBattleResult::OnNextButtonClicked()
{
	switch (PageNum)
	{
	case 0:
		InfoCanvasPanel->SetVisibility(ESlateVisibility::Visible);
		PageNum = 1;
		break;

	case 1:
		// 첫번째 페이지일때
		if (ToNext) PlayAnimation(ToNext);
		if (ToNextCharSpace) PlayAnimation(ToNextCharSpace);
		if (ToNextCharSpace) PlayAnimation(ToNextPlayResult);
		if (ReplayButton) ReplayButton->SetVisibility(ESlateVisibility::Visible);
		if (TextKill) TextKill->SetVisibility(ESlateVisibility::Visible);
		if (TextDeath) TextDeath->SetVisibility(ESlateVisibility::Visible);
		if (TextDealAmount) TextDealAmount->SetVisibility(ESlateVisibility::Visible);

		PageNum = 2;
		
		SetPlayerNickname();
		break;

	case 2:
		// 두번째 페이지일때
		if (OnNextButtonClickDelegate.IsBound())
		{
			OnNextButtonClickDelegate.Execute();
		}

		FTimerHandle LevelTimer;
		GetWorld()->GetTimerManager().SetTimer(LevelTimer, FTimerDelegate::CreateLambda([this] {
			UGameplayStatics::OpenLevel(GetWorld(), TEXT("/Game/WTIIN/Level/MainMenu/MainMenuLevel"));
			}), 0.5f, false);
		PageNum = -1;
		break;
	}

	PlayNextButtonSound();
}

void UWTBattleResult::OnReplayButtonClicked()
{
	PlayNextButtonSound();
	
	ReplayButton->SetIsEnabled(false);
	if (OnReplayButtonClickDelegate.IsBound())
	{
		OnReplayButtonClickDelegate.Execute();
	}
}

void UWTBattleResult::SpawnPreviewActor()
{
	UE_LOG(LogWTOrderCheck, Log, TEXT("%s"), Log_GetFuncName);
	AllyCharacterActors.Empty();
	EnemyCharacterActors.Empty();

	FTransform SpawnTransform;
	SpawnTransform.SetRotation(FQuat(FRotator(0.f, 0.f, 0.f)));
	const float LocationOffset = 10000.f;

	const float YOffset = 300.f;
	for (int i = 0; i < AllyCharacterType.Num(); ++i)
	{
		SpawnTransform.SetLocation(FVector(LocationOffset, LocationOffset + i * YOffset, LocationOffset));
		AWTCharacterPreviewActor* NewActor = GetWorld()->SpawnActor<AWTCharacterPreviewActor>(AWTCharacterPreviewActor::StaticClass(), SpawnTransform);
		if (NewActor)
		{
			NewActor->SetPreviewCharacter(AllyCharacterType[i]);
			UTextureRenderTarget2D* RT = LoadObject<UTextureRenderTarget2D>(nullptr, *AllyRTPaths[i]);
			if (!RT) continue;
			NewActor->SceneCaptureColor->TextureTarget = RT;
			NewActor->RenderTarget = RT;
			UE_LOG(LogTemp, Warning, TEXT("DEBUG: SceneCapture->TextureTarget Address for AllyActor[%d]: %p"), i, NewActor->SceneCaptureColor->TextureTarget.Get()); // 추가
			AllyCharacterActors.Add(NewActor);
			UE_LOG(LogTemp, Log, TEXT("Spawned Ally PreviewActor [%d]"), i);
		}
	}
	
	const float ZOffset = 500.f;
	for (int i = 0; i < EnemyCharacterType.Num(); ++i)
	{
		SpawnTransform.SetLocation(FVector(LocationOffset, LocationOffset + i * YOffset, LocationOffset + ZOffset));
		AWTCharacterPreviewActor* NewActor = GetWorld()->SpawnActor<AWTCharacterPreviewActor>(AWTCharacterPreviewActor::StaticClass(), SpawnTransform);
		if (NewActor)
		{
			NewActor->SetPreviewCharacter(EnemyCharacterType[i]);
			UTextureRenderTarget2D* RT = LoadObject<UTextureRenderTarget2D>(nullptr, *EnemyRTPaths[i]);
			if (!RT) continue;
			NewActor->SceneCaptureColor->TextureTarget = RT;
			NewActor->RenderTarget = RT;
			UE_LOG(LogTemp, Warning, TEXT("DEBUG: SceneCapture->TextureTarget Address for EnemyActor[%d]: %p"), i, NewActor->SceneCaptureColor->TextureTarget.Get()); // 추가
			EnemyCharacterActors.Add(NewActor);
			UE_LOG(LogTemp, Log, TEXT("Spawned Enemy PreviewActor [%d]"), i);
		}
	}

	MappingMaterialToImage();
}

void UWTBattleResult::SetCharacterArray(const TMultiMap<uint8, ECharacterType> InCharTeamInfoMap)
{
	AllyCharacterType.Empty();
	EnemyCharacterType.Empty();
	
	AWTPlayerState* OwningState = GetOwningPlayerState<AWTPlayerState>();
	if (!OwningState) // nullptr 체크
	{
		UE_LOG(LogWTBattleResult, Error, TEXT("SetCharacterArray: OwningState is nullptr!"));
		return; // 또는 적절한 에러 처리
	}

	uint8 OwningTeam = OwningState->GetTeam();
	ECharacterType OwningChar = OwningState->Character;

	FString PlayerUniqueIdStr = TEXT("InvalidID");
	if (APlayerController* PC = GetOwningPlayer())
	{
		if (PC->PlayerState)
		{
			PlayerUniqueIdStr = PC->PlayerState->GetUniqueId().IsValid() ? PC->PlayerState->GetUniqueId()->ToString() : TEXT("NoUniqueId");
		}
	}

	UE_LOG(LogWTBattleResult, Warning, TEXT("VERIFY: Client PlayerController ID: %s, OwningState->GetPlayerName(): %s, OwningState->GetTeam(): %d, OwningState->Character: %d"),
		*PlayerUniqueIdStr, *OwningState->GetPlayerName(), OwningState->GetTeam(), (uint8)OwningState->Character);


	UE_LOG(LogWTOrderCheck, Log, TEXT("MyTeam: %d, MyChar: %d"), OwningTeam, OwningChar);

	AllyCharacterType.Add(OwningChar);

	if (AllyCharacterType.Num() > 0)
	{
		UE_LOG(LogWTBattleResult, Warning, TEXT("AllyCharacterType[0] after adding OwningChar: %d"), (uint8)AllyCharacterType[0]);
	}

	for (const TPair<uint8, ECharacterType>& Pair : InCharTeamInfoMap)
	{
		UE_LOG(LogWTOrderCheck, Log, TEXT("%d - %d"), Pair.Key, Pair.Value);
		if (OwningTeam == Pair.Key && OwningChar == Pair.Value)
		{	// 자기 자신은 이미 add 되어 있음
			continue;
		}

		if (OwningTeam == Pair.Key)
		{	// 로컬 플레이어와 같은 팀이라면 Ally 에 add
			AllyCharacterType.Add(Pair.Value);
		}
		else
		{	// 로컬 플레이어와 같은 팀이 아니라면 enemy 에 add
			EnemyCharacterType.Add(Pair.Value);
		}
	}

	for (ECharacterType& c : AllyCharacterType)
	{
		UE_LOG(LogWTBattleResult, Warning, TEXT("AllyCharacterType: %d"), (uint8)c);
	}

	for (ECharacterType& c : EnemyCharacterType)
	{
		UE_LOG(LogWTBattleResult, Warning, TEXT("EnemyCharacterType: %d"), (uint8)c);
	}

	SpawnPreviewActor();
}

void UWTBattleResult::SetBattleResult(bool Result)
{
	FString BackgroundPath, BannerPath, TextPath;
	if (Result)
	{
		// 승리했을 때
		BackgroundPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/WinDotBackground.WinDotBackground");
		BannerPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/WinDotBanner.WinDotBanner");
		TextPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/win.win");
	}
	else
	{
		// 패배했을 때
		BackgroundPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/DefeatDotBackground.DefeatDotBackground");
		BannerPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/DefeatDotBanner.DefeatDotBanner");
		TextPath = TEXT("/Game/WTIIN/UI/Resource/BattleResult/lose.lose");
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
	for (AWTCharacterPreviewActor* WTActor : AllyCharacterActors)
	{
		if (WTActor) WTActor->SetBattleResult(Result);
	}

	for (AWTCharacterPreviewActor* WTActor : EnemyCharacterActors)
	{
		if (WTActor) WTActor->SetBattleResult(!Result);
	}
}

void UWTBattleResult::SetTextKill(int32 Value)
{
	if (TextKill)
	{
		TextKill->SetText(FText::AsNumber(Value));
	}
}

void UWTBattleResult::SetTextDeath(int32 Value)
{
	if (TextDeath)
	{
		TextDeath->SetText(FText::AsNumber(Value));
	}
}

void UWTBattleResult::SetTextDealAmount(int32 Value)
{
	if (TextDealAmount)
	{
		TextDealAmount->SetText(FText::AsNumber(Value));
	}
}

void UWTBattleResult::SetOtherPlayerResult(uint8 InTeam, ECharacterType InCharType, FString InNickname, int32 InKill, int32 InDeath, int32 InDamage)
{
	AWTPlayerState* OwningState = GetOwningPlayerState<AWTPlayerState>();
	if (!OwningState) // nullptr 체크
	{
		UE_LOG(LogWTBattleResult, Error, TEXT("SetOtherPlayerResult: OwningState is nullptr!"));
		return; // 또는 적절한 에러 처리
	}

	uint8 OwningTeam = OwningState->GetTeam();

	if (OwningTeam == InTeam)
	{	// AllyChar 로 처리
		int32 CharOrder = AllyCharacterType.Find(InCharType);
		if (-1 == CharOrder)
		{
			FTimerHandle ResultHandle;
			GetWorld()->GetTimerManager().SetTimer(ResultHandle, [=, this]()
				{
					this->SetOtherPlayerResult(InTeam, InCharType, InNickname, InKill, InDeath, InDamage);
				}, 0.1f, false);
			return;
		}
		UWidget* KillText = AllyResultArr[CharOrder - 1]->GetChildAt(0);
		if (UTextBlock* TextBlock = Cast<UTextBlock>(KillText))
		{
			TextBlock->SetText(FText::FromString(FString::FromInt(InKill)));
		}

		UWidget* DeathText = AllyResultArr[CharOrder - 1]->GetChildAt(1);
		if (UTextBlock* TextBlock = Cast<UTextBlock>(DeathText))
		{
			TextBlock->SetText(FText::FromString(FString::FromInt(InDeath)));
		}

		UWidget* DamageText = AllyResultArr[CharOrder - 1]->GetChildAt(2);
		if (UTextBlock* TextBlock = Cast<UTextBlock>(DamageText))
		{
			TextBlock->SetText(FText::FromString(FString::FromInt(InDamage)));
		}
	}
	else
	{	// EnemyChar 로 처리
		int32 CharOrder = EnemyCharacterType.Find(InCharType);
		if (-1 == CharOrder)
		{
			FTimerHandle ResultHandle;
			GetWorld()->GetTimerManager().SetTimer(ResultHandle, [=, this]()
				{
					this->SetOtherPlayerResult(InTeam, InCharType, InNickname, InKill, InDeath, InDamage);
				}, 0.1f, false);
			return;
		}
		UWidget* KillText = EnemyResultArr[CharOrder]->GetChildAt(0);
		if (UTextBlock* TextBlock = Cast<UTextBlock>(KillText))
		{
			TextBlock->SetText(FText::FromString(FString::FromInt(InKill)));
		}

		UWidget* DeathText = EnemyResultArr[CharOrder]->GetChildAt(1);
		if (UTextBlock* TextBlock = Cast<UTextBlock>(DeathText))
		{
			TextBlock->SetText(FText::FromString(FString::FromInt(InDeath)));
		}

		UWidget* DamageText = EnemyResultArr[CharOrder]->GetChildAt(2);
		if (UTextBlock* TextBlock = Cast<UTextBlock>(DamageText))
		{
			TextBlock->SetText(FText::FromString(FString::FromInt(InDamage)));
		}
	}
}

void UWTBattleResult::SetMyResult(FString InNickName, int32 InKill, int32 InDeath, int32 InDamage)
{
	SetTextKill(InKill);
	SetTextDeath(InDeath);
	SetTextDealAmount(InDamage);
}

void UWTBattleResult::SetPlayerNickname()
{
	AWTPlayerState* OwningState = GetOwningPlayerState<AWTPlayerState>();
	if (!OwningState) // nullptr 체크
	{
		UE_LOG(LogWTBattleResult, Error, TEXT("SetOtherPlayerNickname: OwningState is nullptr!"));
		return; // 또는 적절한 에러 처리
	}

	if (MyNicknameText)
	{
		MyNicknameText->SetText(FText::FromString(OwningState->GetPlayerName()));
	}

	uint8 OwningTeam = OwningState->GetTeam();

	for (AWTPlayerState* WTPS : TActorRange<AWTPlayerState>(GetWorld()))
	{
		UE_LOG(LogWTBattleResult, Log, TEXT("SetOtherPlayerNickname Ranged For"));
		if (!WTPS)
		{
			return;
		}
		
		if (WTPS == OwningState)
		{
			continue;
		}
		if (OwningTeam == WTPS->GetTeam())
		{	// AllyChar 로 처리
			int32 CharOrder = AllyCharacterType.Find(WTPS->GetCharacterType());
			if (-1 == CharOrder)
			{
				FTimerHandle ResultHandle;
				GetWorld()->GetTimerManager().SetTimer(ResultHandle, [this]() {
					SetPlayerNickname();
					}, 0.1f, false);
				return;
			}

			UWidget* NicknameText = AllyNicknameArr[CharOrder - 1];	// 본인을 제외한 우리팀 닉네임 배열 접근을 위해 -1을 수행.
			if (UTextBlock* TextBlock = Cast<UTextBlock>(NicknameText))
			{
				TextBlock->SetText(FText::FromString(WTPS->GetPlayerName()));
			}
		}
		else
		{	// EnemyChar 로 처리
			int32 CharOrder = EnemyCharacterType.Find(WTPS->GetCharacterType());
			if (-1 == CharOrder)
			{
				FTimerHandle ResultHandle;
				GetWorld()->GetTimerManager().SetTimer(ResultHandle, [this]() {
					SetPlayerNickname();
					}, 0.1f, false);
				return;
			}

			UWidget* NicknameText = EnemyNicknameArr[CharOrder];
			if (UTextBlock* TextBlock = Cast<UTextBlock>(NicknameText))
			{
				TextBlock->SetText(FText::FromString(WTPS->GetPlayerName()));
			}
		}
	}
}

void UWTBattleResult::MappingMaterialToImage()
{
	BaseMaterial = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/WTIIN/MaterialLibrary/M_UI_CharacterDisplay.M_UI_CharacterDisplay"));

	if (!BaseMaterial)
	{
		UE_LOG(LogTemp, Warning, TEXT("BaseMaterial"));
	}

	for (int i = 0; i < AllyCharacterActors.Num(); ++i)
	{
		if (!AllyCharacterActors.IsValidIndex(i)) continue;
		if (!AllyCharacterActors[i]) continue;

		UTexture* RT = Cast<UTexture>(AllyCharacterActors[i]->SceneCaptureColor->TextureTarget);
		if (!RT) continue;

		UMaterialInstanceDynamic* DynamicMat = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		if (!DynamicMat) continue;

		DynamicMat->SetTextureParameterValue(FName("Input"), RT);
		AllyCharacterImages[i]->SetBrushFromMaterial(DynamicMat);
	}

	for (int i = 0; i < EnemyCharacterActors.Num(); ++i)
	{
		if (!EnemyCharacterActors.IsValidIndex(i)) continue;
		if (!EnemyCharacterActors[i]) continue;

		UTexture* RT = Cast<UTexture>(EnemyCharacterActors[i]->SceneCaptureColor->TextureTarget);
		if (!RT) continue;

		UMaterialInstanceDynamic* DynamicMat = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		if (!DynamicMat) continue;

		DynamicMat->SetTextureParameterValue(FName("Input"), RT);
		EnemyCharacterImages[i]->SetBrushFromMaterial(DynamicMat);
	}
}

void UWTBattleResult::SetBGM()
{
	UWorld* World = GetWorld();
	if (World)
	{
		TArray<AActor*> FoundActors;
		UGameplayStatics::GetAllActorsOfClass(World, AWTBGMManager::StaticClass(), FoundActors);
		if (FoundActors.Num() > 1)
		{
			AWTBGMManager* BGMManager = Cast<AWTBGMManager>(FoundActors[0]);
			if (BGMManager)
			{
				const FString Path = "/Game/WTIIN/Sound/BGM/BattleResult";
				BGMManager->LoadBGM(Path);
				BGMManager->PlayBGM();
			}
		}
	}
}
