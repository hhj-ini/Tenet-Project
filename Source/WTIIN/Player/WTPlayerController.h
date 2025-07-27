 // Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ActorIndicator/WTTargetIndicator.h"
#include "ActorIndicator/WTPortalIndicator.h"
#include "ActorIndicator/WTAttackIndicator.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "WTPlayerControllerBase.h"
#include "WTEnum.h"

#include "WTPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTPlayerController : public AWTPlayerControllerBase
{
	GENERATED_BODY()

public:
	AWTPlayerController();

	virtual void OnPossess(APawn* aPawn) override;
	
protected:
	virtual void BeginPlay() override;

// Timer section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTTopBar> WTTopBarWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTTopBar> WTTopBarWidget;
	
public:
	void ChangeTimerText(float RemainingTime);

// TopBar Update Section
public:
	virtual void UpdateTeamScore(uint8 RedTeamScore, uint8 BlueTeamScore) override;

	virtual void SetTopBarImage() override;

// Character Selector Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTSelectCharacter> WTSelectCharacterWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTSelectCharacter> WTSelectCharacterWidget;

	virtual void SetCharacterSelectButton(uint8 InButtonState, AWTPlayerState* InWTPlayerState) override;

public:
	virtual void UpdateSelectCharacterRemainingTime(float InNewTime) override;
	virtual void UpdateSelectCharacterConfirmedImage(APlayerState* InChangedConfirmFlagPlayerState) override;

private:
	UFUNCTION()
	void OnSelectorRemoved();

	UFUNCTION()
	void OnSelectedCharacterChanged(const ECharacterType& InCharacterType);

	UFUNCTION(Server, Reliable)
	void ServerRPCCharacterChangeRequest(const ECharacterType& InCharacterType);

	UFUNCTION()
	void OnCharacterConfirmed();

// Character Selection & Team Selection Section
public:
	UPROPERTY()
	int32 DesiredCharacterIndex;  // 1 ~ 7

	UPROPERTY()
	uint8 DesiredTeam;            // 예: 0 (Red), 1 (Blue)

protected:
// 입력 처리 함수 (1~7번 키, 팀 전환 키)
	UFUNCTION()
	void OnSelectCharacter1();
	UFUNCTION()
	void OnSelectCharacter2();
	UFUNCTION()
	void OnSelectCharacter3();
	UFUNCTION()
	void OnSelectCharacter4();
	UFUNCTION()
	void OnSelectCharacter5();
	UFUNCTION()
	void OnSelectCharacter6();
	UFUNCTION()
	void OnSelectCharacter7();

	UFUNCTION()
	void OnToggleTeam();

	// 서버 RPC로 변경 요청 전달하는 함수
	UFUNCTION(Server, Reliable)
	void ServerRPCChangeSelection(int32 NewCharacterIndex, uint8 NewTeam);

	// Replication Section
	UFUNCTION(Server, Reliable)
	void ServerRPCCharacterConfirmed();

public:
	UFUNCTION(Client, Reliable)
	void ClientRPCButtonState(uint8 InNewState, class AWTPlayerState* InWTPlayerState);


// KillLog Widget Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTKillLog> WTKillLogWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TArray<TObjectPtr<class UWTKillLog>> WTKillLogWidgetArray;

public:
	UFUNCTION(Client, Reliable)
	void ClientRPCKillLogUpdate(APlayerState* InkillerPlayerState, APlayerState* InDeadPlayerState);

// Result Widget Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTBattleResult> WTBattleResultWidgetClass;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTBattleResult> WTBattleResultWidget;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTScreenOverlayWidget> WTScreenOverlayWidgetClass;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTScreenOverlayWidget> WTScreenOverlayWidget;

public:
	virtual void ShowResultWidget(bool InResult) override;

	void GameOverWidget();

private:
	UFUNCTION()
	void BattleResultOnClickNextButton();

	UFUNCTION()
	void BattleResultOnClickReplayButton();

// Rematch Widget Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTMatchingWaitingWidget> WTMatchLoadingWidgetClass;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTMatchingWaitingWidget> WTMatchLoadingWidget;

private:
	void ShowDecidedMapImage(const short InMapId);

// Ready Timer Widget Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTReadyTimerWidget> WTReadyTimerWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTReadyTimerWidget> WTReadyTimerWidget;

// Respawn Section
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTRespawnProgressBar> WTRespawnProgressBarClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTRespawnProgressBar> WTRespawnProgressBar;

	void AddRespawnProgressBar();

	void EarlyRemoveRespawnProgressBar();
};
