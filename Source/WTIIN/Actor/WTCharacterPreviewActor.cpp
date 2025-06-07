// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTCharacterPreviewActor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Animation/AnimSequence.h"

// Sets default values
AWTCharacterPreviewActor::AWTCharacterPreviewActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Root"));
	RootComponent = SceneRoot;

	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Skeletal Mesh"));
	SkeletalMesh->SetupAttachment(SceneRoot);
	SkeletalMesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	SkeletalMesh->SetRelativeLocation(FVector::ZeroVector);
	SkeletalMesh->SetAnimationMode(EAnimationMode::AnimationCustomMode);

	CameraPosition = CreateDefaultSubobject<USceneComponent>(TEXT("Camera Position"));
	CameraPosition->SetupAttachment(SceneRoot);
	CameraPosition->SetRelativeLocation(FVector(150.f, 0.f, 100.f));
	CameraPosition->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));

	SceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("Scene Capture"));
	SceneCapture->SetupAttachment(CameraPosition);
	SceneCapture->CaptureSource = ESceneCaptureSource::SCS_FinalColorHDR;
	SceneCapture->bCaptureEveryFrame = true;
	SceneCapture->bCaptureOnMovement = false;
	SceneCapture->ShowOnlyActors.Add(this);
}

// Called when the game starts or when spawned
void AWTCharacterPreviewActor::BeginPlay()
{
	Super::BeginPlay();

	// MappingRenderTexture();

	if (SceneCapture)
	{
		// SceneCapture->ShowOnlyActors.Add(this);
		if (SceneCapture->TextureTarget)
		{
			SceneCapture->TextureTarget->ClearColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.0f);
		}
	}
}

void AWTCharacterPreviewActor::SetPreviewCharacter(ECharacterType Character)
{
	MyCharacterType = Character;

	FString CharacterName;
	switch (Character)
	{
	case ECharacterType::Descent: CharacterName = TEXT("Descent"); break;
	case ECharacterType::Rico:    CharacterName = TEXT("Rico");    break;
	case ECharacterType::Mad:     CharacterName = TEXT("Mad");     break;
	case ECharacterType::Sley:    CharacterName = TEXT("Sley");    break;
	case ECharacterType::Sig:     CharacterName = TEXT("Sig");     break;
	case ECharacterType::Tabi:    CharacterName = TEXT("Tabi");    break;
	case ECharacterType::Force:   CharacterName = TEXT("Force");   break;
	default:
		UE_LOG(LogTemp, Warning, TEXT("SetPreviewCharacter: Unknown ECharacterType %d"), static_cast<uint8>(Character));
		return;
	}

	const FString AssetPath = FString::Printf(TEXT("/Game/WTIIN/Model/%s/SM_%s.SM_%s"), *CharacterName, *CharacterName, *CharacterName);
	UE_LOG(LogTemp, Log, TEXT("SetPreviewCharacter: Type = %s, AssetPath = %s"), *CharacterName, *AssetPath);

	USkeletalMesh* TargetMesh = LoadObject<USkeletalMesh>(nullptr, *AssetPath);

	if (TargetMesh)
	{
		SkeletalMesh->SetSkeletalMesh(TargetMesh);
		UE_LOG(LogTemp, Log, TEXT("SetPreviewCharacter: Mesh successfully loaded and applied for %s"), *CharacterName);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SetPreviewCharacter: Failed to load mesh at path: %s"), *AssetPath);
	}

	MappingRenderTexture();
}

void AWTCharacterPreviewActor::SetBattleResult(bool Result)
{
	UE_LOG(LogTemp, Warning, TEXT("SetBattleResult"));

	// 애니메이션 로드하기
	FString CharacterName;
	switch (MyCharacterType)
	{
	case ECharacterType::Descent: CharacterName = TEXT("Descent"); break;
	case ECharacterType::Rico:    CharacterName = TEXT("Rico");    break;
	case ECharacterType::Mad:     CharacterName = TEXT("Mad");     break;
	case ECharacterType::Sley:    CharacterName = TEXT("Sley");    break;
	case ECharacterType::Sig:     CharacterName = TEXT("Sig");     break;
	case ECharacterType::Tabi:    CharacterName = TEXT("Tabi");    break;
	case ECharacterType::Force:   CharacterName = TEXT("Force");   break;
	default: return;
	}

	const FString ResultName = Result ? TEXT("Win") : TEXT("Defeat");
	const FString AssetPath = FString::Printf(
		TEXT("/Game/WTIIN/Animation/%s/%s%s.%s%s"),
		*CharacterName, *CharacterName, *ResultName, *CharacterName, *ResultName
	);

	UAnimSequence* ResultAnim = LoadObject<UAnimSequence>(nullptr, *AssetPath);
	if (ResultAnim)
	{
		AnimationToPlay = ResultAnim;
		SkeletalMesh->PlayAnimation(ResultAnim, false);
		UE_LOG(LogTemp, Warning, TEXT("Load Animation Successed"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Load Animation Failed"));
	}
}

void AWTCharacterPreviewActor::MappingRenderTexture()
{
	//if (!SceneCapture) return;

	//if (SceneCapture->TextureTarget) SceneCapture->TextureTarget = nullptr;

	//const int32 TextureSize = 1024;
	//UTextureRenderTarget2D* NewRenderTarget = NewObject<UTextureRenderTarget2D>(this, TEXT("DynamicRenderTarget"), RF_Transient);
	//if (NewRenderTarget)
	//{
	//	NewRenderTarget->RenderTargetFormat = RTF_RGBA8;
	//	NewRenderTarget->InitAutoFormat(TextureSize, TextureSize);
	//	NewRenderTarget->ClearColor = FLinearColor::Transparent;
	//	NewRenderTarget->UpdateResourceImmediate(true);

	//	SceneCapture->TextureTarget = NewRenderTarget;
	//	UE_LOG(LogTemp, Log, TEXT("%s : Created and assigned new dynamic RenderTarget"), *GetName());
	//}
	//else
	//{
	//	UE_LOG(LogTemp, Error, TEXT("%s : Failed to create dynamic RenderTarget"), *GetName());
	//}

	const FString MyName = GetName();
	FString Path;
	
	if (MyName.Contains("0")) Path = TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Ally1.RT_Ally1");
	else if (MyName.Contains("1")) Path = TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Ally2.RT_Ally2");
	else if (MyName.Contains("2")) Path = TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Ally3.RT_Ally3");
	else if (MyName.Contains("3")) Path = TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Enemy1.RT_Enemy1");
	else if (MyName.Contains("4")) Path = TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Enemy2.RT_Enemy2");
	else if (MyName.Contains("5")) Path = TEXT("/Game/WTIIN/UI/Resource/BattleResult/RenderTexture/RT_Enemy3.RT_Enemy3");

	UTextureRenderTarget2D* RT = LoadObject<UTextureRenderTarget2D>(nullptr, *Path);
	if (RT && SceneCapture)
	{
		SceneCapture->TextureTarget = RT;
	}
	UE_LOG(LogTemp, Log, TEXT("%s : Assigned RenderTarget %s"), *GetName(), RT ? *RT->GetName() : TEXT("nullptr"));

	UE_LOG(LogTemp, Log, TEXT("[%s] SceneCapture TextureTarget: %s"),
		*GetName(),
		SceneCapture && SceneCapture->TextureTarget
		? *SceneCapture->TextureTarget->GetName()
		: TEXT("nullptr"));
}

// Called every frame
void AWTCharacterPreviewActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

