// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Image.h"
#include "WTMoveButtonWidget.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnMoveTouchStartedDelegate, const FGeometry&, const FPointerEvent&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnMoveTouchMovedDelegate, const FGeometry&, const FPointerEvent&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnMoveTouchEndedDelegate, const FGeometry&, const FPointerEvent&);

/**
 * 
 */
UCLASS()
class WTIIN_API UWTMoveButtonWidget : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

public:
	// UMG 위젯에 바인딩할 이미지들 (UMG 에서 앵커와 정렬은 중앙(0.5, 0.5)으로 설정할 것)
	UPROPERTY(meta = (BindWidget))
	UImage* MoveButtonBase;

	UPROPERTY(meta = (BindWidget))
	UImage* DraggingMoveButton;

	UPROPERTY(meta = (BindWidget))
	UImage* MoveGuideImage;

public:
	// 터치 이벤트 델리게이트
	FOnMoveTouchStartedDelegate OnMoveTouchStarted;
	FOnMoveTouchMovedDelegate OnMoveTouchMoved;
	FOnMoveTouchEndedDelegate OnMoveTouchEnded;

	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;

	// 현재 드래그된 노브의 오프셋 반환 (이미 내부에 CurrentKnobOffset에 저장됨)
	FVector2D GetCurrentKnobOffset() const { return CurrentKnobOffset; }

public:
	void SetInputEnabled(bool bEnabled);
	void SetButtonOpacity(float Opacity);

	FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
	FReply NativeOnMouseMove(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);
	FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent);

private:
	// 터치 중 눌림 상태
	bool bIsButtonPressed = false;
	// 터치 종료 후 중앙 복귀 애니메이션 플래그
	bool bAnimatingReturn = false;

	bool bInputEnabled = true;

	// 조이스틱의 중심(MoveButtonImage의 중심, 절대 좌표)
	FVector2D JoystickCenter;
	// 현재 노브(DraggingMovekButtonImage)의 오프셋
	FVector2D CurrentKnobOffset;

	// 중앙으로 복귀하는 애니메이션 속도 (보간 속도)
	UPROPERTY(EditAnywhere, Category = "Joystick")
	float ReturnSpeed = 5.0f;

	// 노브 이미지의 RenderTranslation을 사용하여 위치 업데이트하는 함수
	void UpdateKnobPosition(const FVector2D& Delta);

};
