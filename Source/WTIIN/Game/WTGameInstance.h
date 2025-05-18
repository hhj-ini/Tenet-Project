// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WTGameInstance.generated.h"


/**
 * 
 */
UCLASS()
class WTIIN_API UWTGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	/** 메인메뉴에서 선택된 캐릭터 클래스 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Character")
	TSubclassOf<AActor> SelectedCharacter;


};
