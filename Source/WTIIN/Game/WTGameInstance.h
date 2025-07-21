// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Backend/LobbyClient.h"
#include "WTGameInstance.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnMatchSuccess, const short /*MapId*/);
/**
 * 
 */
UCLASS()
class WTIIN_API UWTGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	FOnMatchSuccess OnMatchSuccess;

	virtual void Init() override;
	virtual void Shutdown() override;

	UFUNCTION(BlueprintCallable, category = "Backend")
	void SendMatchingPacket();

	UFUNCTION(BlueprintCallable, category = "Backend")
	void SendMatchingCancelPacket();

	UFUNCTION(BlueprintCallable, category = "Backend")
	void SendQuitGame();

	UFUNCTION(BlueprintCallable, category = "Backend")
	void SendLogin();

public:
	/** 메인메뉴에서 선택된 캐릭터 클래스 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Character")
	TSubclassOf<AActor> SelectedCharacter;

private:
#if !UE_SERVER
	std::unique_ptr<LobbyClient> Client;
	std::shared_ptr<boost::asio::io_context> IOContext;
	std::unique_ptr<std::thread> IOThread;

	uint8 bMatcingReqeustState : 1 = false;
#endif
};
