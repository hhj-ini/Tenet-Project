// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WTSoundController.h"
#include "Interface/WTPlayerControllerInterface.h"
#include "WTPlayerControllerBase.generated.h"

/**
 * 
 */
UCLASS()
class WTIIN_API AWTPlayerControllerBase : public AWTSoundController, public IWTPlayerControllerInterface
{
	GENERATED_BODY()
	
public:
	AWTPlayerControllerBase();

	virtual void BeginPlay();

	void Attack();
	void Skill();

// Loading Widget Section
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = HUD)
	TSubclassOf<class UWTLoadingBeforeIngame> WTLoadingWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = HUD)
	TObjectPtr<class UWTLoadingBeforeIngame> WTLoadingWidget;

public:
	UFUNCTION()
	void EndLoading();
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
	// 드래그 중 계산된 Δ를 저장해 두는 변수
	FVector2D CachedSkillDragDelta;

	// 드래그 중 계산된 Δ를 저장해 두는 변수
	FVector2D CachedAttackDragDelta;

private:
	// 0.2초 뒤에 생성할 때 사용할 정보
	FVector PendingAttackBase;
	float   PendingAttackYaw = 0.f;
	bool    bPendingAttackSpawn = false;

	// 타이머 핸들
	FTimerHandle AttackIndicatorTimerHandle;

	// 타이머가 만료됐을 때 호출될 함수
	void SpawnPendingAttackIndicator();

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
	bool bIsAttackButtonPressed = false;
	bool bIsSkillButtonPressed = false;
	bool bIsMoveButtonPressed = false;
	FVector2D AttackButtonInitialPosition;

	// 마지막 드래그 오프셋을 저장
	FVector2D CachedMoveOffset;

	// 오프셋을 받아 실제 AddMovementInput 호출
	void ProcessMoveInput(const FVector2D& Offset);

protected:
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
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Indicator)
	TObjectPtr<class AWTSkillRangeIndicator> CurrentSkillIndicator;

	// Portal Indicator Section
	UPROPERTY()
	TObjectPtr < class AWTPortalIndicator> CurrentPortalIndicator;

// Attack Indicator Section
public:
	FORCEINLINE virtual FVector GetFinalAttackIndicatorLocation() const override { return FinalTargetIndicatorLocation; }

private:
	// Sig 전용
	UPROPERTY()
	TObjectPtr<class AWTTargetIndicator> CurrentTargetIndicator; 

	FVector FinalTargetIndicatorLocation; 

	// 공용 Attack 인디케이터
	UPROPERTY()
	TObjectPtr<class AWTAttackIndicator> CurrentAttackIndicator; 

// Set Input Enable
public:
	virtual void SetAttackWidgetInput(bool NewState);
	virtual void SetSkillWidgetInput(bool NewState);
	virtual void SetMoveWidgetInput(bool NewState);
	virtual void SetControllerInput(bool NewState);
	void AddControllerToViewport();

	// Replication Section
	UFUNCTION(Server, Reliable)
	void ServerRPCSetCachedSkillRemote(FVector_NetQuantize NewRotation);

public:
	virtual void SetTopBarImage();
	virtual void UpdateTeamScore(uint8 RedTeamScore, uint8 BlueTeamScore);
	virtual void SetCharacterSelectButton(uint8 InButtonState, class AWTPlayerState* InWTPlayerState);
	virtual void UpdateSelectCharacterRemainingTime(float InNewTime);
	virtual void UpdateSelectCharacterConfirmedImage(APlayerState* InPlayerState);
	virtual void ShowResultWidget(bool InResult);
};
