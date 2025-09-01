// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTCharacterPreviewActor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Animation/AnimSequence.h"
#include "Components/SpotLightComponent.h"

// Sets default values
AWTCharacterPreviewActor::AWTCharacterPreviewActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> PP(TEXT("Material'/Game/WTIIN/MaterialLibrary/PostProcess/M_PP_Outline.M_PP_Outline'"));
	if (PP.Succeeded())
	{
		OutlinePostProcess = PP.Object;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Outline PPM not found."));
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> CaptureMaterialRef(TEXT("Material'/Game/WTIIN/MaterialLibrary/M_CaptureCharacter.M_CaptureCharacter'"));
	if (CaptureMaterialRef.Succeeded())
	{
		CapturePostProcess = CaptureMaterialRef.Object;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("CaptureMaterialRef not found."));
	}

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Root"));
	RootComponent = SceneRoot;

	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Skeletal Mesh"));
	SkeletalMesh->SetupAttachment(SceneRoot);
	SkeletalMesh->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	SkeletalMesh->SetRelativeLocation(FVector::ZeroVector);
	SkeletalMesh->SetAnimationMode(EAnimationMode::AnimationCustomMode);
	SkeletalMesh->SetRenderCustomDepth(true); 
	SkeletalMesh->SetCustomDepthStencilWriteMask(ERendererStencilMask::ERSM_Default);

	// Depth 관련
	SkeletalMesh->SetRenderCustomDepth(true);
	SkeletalMesh->SetCustomDepthStencilValue(1);
	SkeletalMesh->SetCustomDepthStencilWriteMask(ERendererStencilMask::ERSM_Default);
	SkeletalMesh->SetRenderInMainPass(true);

	SceneCapture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("Scene Capture"));
	SceneCapture->SetupAttachment(CameraPosition);
	SceneCapture->bCaptureEveryFrame = true;
	SceneCapture->bCaptureOnMovement = false;

	SceneCapture->PrimitiveRenderMode = ESceneCapturePrimitiveRenderMode::PRM_RenderScenePrimitives;
	SceneCapture->CaptureSource = ESceneCaptureSource::SCS_FinalColorHDR;
	SceneCapture->ShowFlags.SetPostProcessing(true);

	if (SceneCapture->TextureTarget)
	{
		SceneCapture->TextureTarget->ClearColor = FLinearColor::Black;
	}

	CameraPosition = CreateDefaultSubobject<USceneComponent>(TEXT("Camera Position"));
	CameraPosition->SetupAttachment(SceneRoot);
	CameraPosition->SetRelativeLocation(FVector(150.f, 0.f, 100.f));
	CameraPosition->SetRelativeRotation(FRotator(0.f, 180.f, 0.f));

	SpotLight = CreateDefaultSubobject<USpotLightComponent>(TEXT("SpotLight"));
	SpotLight->SetupAttachment(CameraPosition);
	SpotLight->SetIntensity(3000.f);
	SpotLight->SetMobility(EComponentMobility::Stationary);
	SpotLight->SetCastShadows(false);
}

// Called when the game starts or when spawned
void AWTCharacterPreviewActor::BeginPlay()
{
	Super::BeginPlay();

	if (SceneCapture) 
	{
		if (OutlinePostProcess)
		{
			// SceneCapture->PostProcessSettings.AddBlendable(OutlinePostProcess, 1.0f);
		}
		if (CapturePostProcess)
		{
			SceneCapture->PostProcessSettings.AddBlendable(CapturePostProcess, 1.0f);
			UE_LOG(LogTemp, Warning, TEXT("CaptureMaterial is applied"));
		}

		int32 BlendableCount = SceneCapture->PostProcessSettings.WeightedBlendables.Array.Num();
		UE_LOG(LogTemp, Warning, TEXT("Final number of blendables in SceneCapture: %d"), BlendableCount);

		for (const FWeightedBlendable& Blendable : SceneCapture->PostProcessSettings.WeightedBlendables.Array)
		{
			if (Blendable.Object)
			{
				UE_LOG(LogTemp, Log, TEXT("Found Blendable: %s with weight %f"), *Blendable.Object->GetName(), Blendable.Weight);
			}
		}
	}
	if (SkeletalMesh)
	{
		UE_LOG(LogTemp, Log, TEXT("SkeletalMesh bRenderCustomDepth: %s"), (SkeletalMesh->bRenderCustomDepth ? TEXT("True") : TEXT("False")));
		UE_LOG(LogTemp, Log, TEXT("SkeletalMesh CustomDepthStencilValue: %d"), SkeletalMesh->CustomDepthStencilValue);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("SkeletalMesh is NULLPTR!"));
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

	UE_LOG(LogTemp, Log, TEXT("캐릭터이름: %s, 결과: %s"), *CharacterName, *ResultName);

	UAnimSequence* ResultAnim = LoadObject<UAnimSequence>(nullptr, *AssetPath);
	if (ResultAnim)
	{
		AnimationToPlay = ResultAnim;
		SkeletalMesh->PlayAnimation(ResultAnim, true);
		UE_LOG(LogTemp, Warning, TEXT("Load Animation Successed"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Load Animation Failed"));
	}
}

void AWTCharacterPreviewActor::SetIdle()
{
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

	FString Idle = TEXT("Idle");
	const FString AssetPath = FString::Printf(
		TEXT("/Game/WTIIN/Animation/%s/%s%s.%s%s"),
		*CharacterName, *CharacterName, *Idle, *CharacterName, *Idle
	);

	UAnimSequence* ResultAnim = LoadObject<UAnimSequence>(nullptr, *AssetPath);
	if (ResultAnim)
	{
		AnimationToPlay = ResultAnim;
		SkeletalMesh->PlayAnimation(ResultAnim, true);
	}
}

// Called every frame	
void AWTCharacterPreviewActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

