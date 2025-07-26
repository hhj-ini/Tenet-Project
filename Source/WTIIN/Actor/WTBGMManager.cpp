// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBGMManager.h"
#include "Components/AudioComponent.h"


// Sets default values
AWTBGMManager::AWTBGMManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	RootComponent = AudioComponent;
}

// Called when the game starts or when spawned
void AWTBGMManager::BeginPlay()
{
	Super::BeginPlay();

	if (LoadBGM())
	{
		AudioComponent->SetSound(BGMSound);
		AudioComponent->Play();
	}
}

bool AWTBGMManager::LoadBGM()
{
	// 레벨 이름 추출
	FString LevelName = GetWorld()->GetMapName();
	LevelName.RemoveFromStart(GetWorld()->StreamingLevelsPrefix);

	FString Path;
	if (LevelName == "MainMenuLevel")	Path = TEXT("/Game/WTIIN/Sound/BGM/Lobby");
	else if (LevelName == "Tutorial")	Path = TEXT("/Game/WTIIN/Sound/BGM/Forest");
	else if (LevelName == "Desert")		Path = TEXT("/Game/WTIIN/Sound/BGM/Desert");
	else if (LevelName == "Forest")		Path = TEXT("/Game/WTIIN/Sound/BGM/Forest");
	else if (LevelName == "City")		Path = TEXT("/Game/WTIIN/Sound/BGM/City");
	else if (LevelName == "Practice")	Path = TEXT("/Game/WTIIN/Sound/BGM/Forest");
	else								Path = TEXT("/Game/WTIIN/Sound/BGM/Forest"); // 로드할 BGM을 찾지 못했을 경우 Forest BGM 재생

	BGMSound = LoadObject<USoundBase>(nullptr, *Path);
	UE_LOG(LogTemp, Warning, TEXT("Current BGM Sound Path: %s"), *Path);

	if (BGMSound)
	{
		AudioComponent->SetSound(BGMSound);
		UE_LOG(LogTemp, Warning, TEXT("BGM Load Succeed"));
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("BGM Load Failed"));
	return false;
}

bool AWTBGMManager::LoadBGM(FString Path)
{
	BGMSound = LoadObject<USoundBase>(nullptr, *Path);

	if (BGMSound)
	{
		AudioComponent->SetSound(BGMSound);
		UE_LOG(LogTemp, Warning, TEXT("BGM Load Succeed"));
		return true;
	}
	UE_LOG(LogTemp, Warning, TEXT("Current BGM Sound Path: %s"), *Path);

	UE_LOG(LogTemp, Warning, TEXT("BGM Load Failed"));
	return false;
}

void AWTBGMManager::PlayBGM()
{
	if (BGMSound)
	{
		AudioComponent->SetSound(BGMSound);
		AudioComponent->Play();
	}
}

