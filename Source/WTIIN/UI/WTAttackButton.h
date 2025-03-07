// Fill out your copyright notice in the Description page of Project Settings.


#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "WTAttackButton.generated.h"

// 델리게이트 선언 (매개변수 이름 없이 타입만 전달)
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAttackTouchStartedDelegate, const FGeometry&, const FPointerEvent&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAttackTouchMovedDelegate, const FGeometry&, const FPointerEvent&);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAttackTouchEndedDelegate, const FGeometry&, const FPointerEvent&);

/**
 * UWTAttackButton
 * 기존에는 클릭만 처리했지만, 이제 터치 시작, 이동, 종료 이벤트도 노출합니다.
 */
UCLASS()
class WTIIN_API UWTAttackButton : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	// 기존 버튼 클릭 이벤트
	UFUNCTION()
	void OnAttackButtonClicked();

public:
	// 바인딩된 버튼 (위젯 블루프린트에서 연결)
	UPROPERTY(meta = (BindWidget))
	UButton* AttackButton;

	// 터치 이벤트 델리게이트 선언
	FOnAttackTouchStartedDelegate OnAttackTouchStarted;
	FOnAttackTouchMovedDelegate OnAttackTouchMoved;
	FOnAttackTouchEndedDelegate OnAttackTouchEnded;

	// UUserWidget의 터치 이벤트 오버라이드 (반환형을 FReply로 수정)
	virtual FReply NativeOnTouchStarted(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchMoved(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
	virtual FReply NativeOnTouchEnded(const FGeometry& InGeometry, const FPointerEvent& InGestureEvent) override;
};