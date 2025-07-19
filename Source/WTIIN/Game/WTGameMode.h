// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Interface/WTGameInterface.h"
#include "WTEnum.h"
#include "WTGameMode.generated.h"

class AWTGameState;

/**
 * 
 */
UCLASS()
class WTIIN_API AWTGameMode : public AGameModeBase, public IWTGameInterface
{
	GENERATED_BODY()
	
public:
	AWTGameMode();
	virtual void OnPlayerKilled(AController* KillerController, AController* DeadController, APawn* KillerCharacter) override;
	virtual void StartPlay() override;
	virtual FTransform GetPlayerStartTransform(uint8 Team) const override;
	virtual void PostLogin(APlayerController* NewPlayer) override;

	void RestartPlayer(AController* NewPlayer);

	bool TryChangeCharacter(const AController* InController, const ECharacterType& InCharacterType);

	void SetPlayerSelectedCharacter(AController* NewPlayer);

	virtual void Logout(AController* Exiting) override;

protected:
	void BeginPlay();
	virtual void GameTimerUpdate() override;

	virtual void HandleStartingNewPlayer_Implementation(APlayerController* NewPlayer) override;

	UClass* GetDefaultPawnClassForController(AController* Controller);

	FTimerHandle InGameTimerHandle;

	void SelectTimerUpdate();

	FTimerHandle SelectTimerHandle;

	void GameOver(AWTGameState* InGameState);
private:
	void SelectRandomCharacter();

private:
	TArray<TObjectPtr<class AWTPlayerStart>> RedTeamStartArray;
	TArray<TObjectPtr<class AWTPlayerStart>> BlueTeamStartArray;

	uint8 CharacterCount; // 데모 시연용 캐릭터 지정.
};
