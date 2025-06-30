// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ActorIndicator/WTTargetIndicator.h"
#include "ActorIndicator/WTPortalIndicator.h"
#include "ActorIndicator/WTAttackIndicator.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "WTEnum.h"

#include "WTPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTPlayerController : public APlayerController, public IWTPlayerControllerInterface
{
	GENERATED_BODY()

public:
	AWTPlayerController();

	void Attack();
	void Skill();

	virtual void OnPossess(APawn* aPawn) override;
	
protected:
	virtual void BeginPlay() override;

// Timer section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTTopBar> WTTopBarWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTTopBar> WTTopBarWidget;

protected:
	void RefreshTimer();
	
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

	virtual void SetCharacterSelectButton(uint8 InButtonState) override;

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

// Loading Widget Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTLoadingBeforeIngame> WTLoadingWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTLoadingBeforeIngame> WTLoadingWidget;


// Player Input Button Section
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTAttackButton> AttackButtonClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTAttackButton> AttackButtonWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTSkillButtonWidget> SkillButtonClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTSkillButtonWidget> SkillButtonWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTMoveButtonWidget> MoveButtonClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTMoveButtonWidget> MoveButtonWidget;

private:
	bool bIsAttackButtonPressed = false;
	bool bIsSkillButtonPressed = false;
	bool bIsMoveButtonPressed = false;
	FVector2D AttackButtonInitialPosition;

	// 마지막 드래그 오프셋을 저장
	FVector2D CachedMoveOffset;

	// 오프셋을 받아 실제 AddMovementInput 호출
	void ProcessMoveInput(const FVector2D & Offset);

// 새로운 델리게이트 핸들러 선언 (UFUNCTION 필요)
public:
	UFUNCTION()
	void OnAttackButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnAttackButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnAttackButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnSkillButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnSkillButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnSkillButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnMoveButtonPressed(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnMoveButtonDragged(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

	UFUNCTION()
	void OnMoveButtonReleased(const FGeometry& MyGeometry, const FPointerEvent& InMouseEvent);

private:
	UPROPERTY(VisibleAnywhere, Category = "Skill")
	FVector CachedSkillRemote; // 스킬 관련 동기화위한 변수 : 리코 스킬 사용시 방향 / 스킬인디케이터 사용 캐릭터의 스킬 스폰 위치 동기화용 

public:
	UFUNCTION()
	FORCEINLINE FVector GetCachedSkillRemote() override { return CachedSkillRemote; } 
	// 의존성 줄이기 위해서 인터페이스에 vector 값 얻을 수 있는 함수 상속받음.

	// 매 프레임 이동 입력 재생용
	virtual void PlayerTick(float DeltaTime) override;

protected:
	FVector2D SkillButtonInitialPosition;

public:
	bool IsAttackButtonPressed() const { return bIsAttackButtonPressed; }

// Skill Range Indicator Section
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Indicator)
	TObjectPtr<class AWTSkillRangeIndicator> CurrentSkillIndicator;

// Portal Indicator Section
public:
	UPROPERTY()
	TObjectPtr<class AWTPortalIndicator> CurrentPortalIndicator;

// Attack Indicator Sectoin
public:
	FORCEINLINE virtual FVector GetFinalAttackIndicatorLocation() const override { return FinalTargetIndicatorLocation; }

private:
	UPROPERTY()
	TObjectPtr<class AWTTargetIndicator> CurrentTargetIndicator; // Sig

	FVector FinalTargetIndicatorLocation; // 공통 인디케이터

	UPROPERTY()
	TObjectPtr<class AWTAttackIndicator> CurrentAttackIndicator;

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
	void ServerRPCSetCachedSkillRemote(FVector_NetQuantize NewRotation);

	UFUNCTION(Server, Reliable)
	void ServerRPCCharacterConfirmed();

public:
	UFUNCTION(Client, Reliable)
	void ClientRPCButtonState(uint8 InNewState);

// Set Input Enable
public:
	virtual void SetAttackWidgetInput(bool NewState);
	virtual void SetSkillWidgetInput(bool NewState);
	virtual void SetMoveWidgetInput(bool NewState);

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

public:
	virtual void ShowResultWidget(bool InResult) override;

private:
	UFUNCTION()
	void BattleResultOnClickNextButton();

	UFUNCTION()
	void BattleResultOnClickReplayButton();

// Rematch Widget Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UUserWidget> WTMatchLoadingWidgetClass;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UUserWidget> WTMatchLoadingWidget;

// Ready Timer Widget Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTReadyTimerWidget> WTReadyTimerWidgetClass;

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTReadyTimerWidget> WTReadyTimerWidget;
};
