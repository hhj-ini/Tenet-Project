// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/WTCharacterNonPlayer.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Actor/WTRespawnCircle.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UI/WTWidgetComponent.h"
#include "UI/WTHpBarWidget.h"
#include "UI/WTEnergyBarWidget.h"
#include "Engine/World.h"
#include "Engine/Engine.h"

AWTCharacterNonPlayer::AWTCharacterNonPlayer()
{
	// 현재 디버그용 캐릭터 선택
	SelectedCharacter = FName("Tabi");
}

void AWTCharacterNonPlayer::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	// 기본 클래스에서 이미 바인딩된 OnHpZero를 제거하고,
	// 파생 클래스의 SetDead()로 다시 바인딩합니다.
	if (Stat)
	{
		Stat->OnHpZero.RemoveAll(this);
		Stat->OnHpZero.AddUObject(this, &AWTCharacterNonPlayer::SetDead);
	}
}


void AWTCharacterNonPlayer::SetDead()
{
	Super::SetDead();

	// 사망 당시의 위치를 저장
	SavedDeadLocation = GetActorLocation();

	// 원형 액터(RespawnCircle)를 현재 위치에 스폰
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	AWTRespawnCircle* RespawnCircle = GetWorld()->SpawnActor<AWTRespawnCircle>(
		AWTRespawnCircle::StaticClass(), SavedDeadLocation, FRotator::ZeroRotator, SpawnParams);

	if (RespawnCircle)
	{
		// RespawnCircle이 소멸할 때 부활 함수 호출 (델리게이트 바인딩)
		RespawnCircle->OnExpired.AddDynamic(this, &AWTCharacterNonPlayer::RespawnAtLocation);
	}

	// Destroy()를 여기서 호출하지 않고, 부활 시점에 초기화 및 위치 재설정
}


void AWTCharacterNonPlayer::RespawnAtLocation()
{
	UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("AWTCharacterNonPlayer::RespawnAtLocation"));
    // 1안 : ameMode에 부활 함수를 호출하여 새로운 NonPlayer 액터를 생성
    // 2안 : 액터의 변수를 초기화하고 위치를 재설정하는 방식

	// 부활할 위치로 이동 (명시적)
	SetActorLocation(SavedDeadLocation);

	// 충돌 활성화
	SetActorEnableCollision(true);

	// 숨겨진 액터를 다시 보이게 함 (필요 시)
	SetActorHiddenInGame(false);

	// 스텟 디폴트로 재설정
	if (Stat)
	{
		Stat->SetCharacter(SelectedCharacter);

	}
	UE_LOG(LogTemp, Log, TEXT("NonPlayer respawned at location: %s"), *SavedDeadLocation.ToString()); 

	MulticastRPCRespawnNPC(this);
}

void AWTCharacterNonPlayer::MulticastRPCRespawnNPC_Implementation(AWTCharacterNonPlayer* CharacterToPlay)
{
	UE_LOG(LogTemp, Log, TEXT("%s"), TEXT("AWTCharacterNonPlayer::ClientRPCRespawnNPC"));
	// 이동 모드를 다시 걷기(Walking)로 전환
	CharacterToPlay->GetCharacterMovement()->SetMovementMode(EMovementMode::MOVE_Walking);

	// 충돌 활성화
	CharacterToPlay->SetActorEnableCollision(true);

	// 숨겨진 액터를 다시 보이게 함 (필요 시)
	CharacterToPlay->SetActorHiddenInGame(false);

	// 위젯 다시 보이도록 설정
	if (CharacterToPlay->HpBar)
	{
		CharacterToPlay->HpBar->SetHiddenInGame(false);
	}
	if (CharacterToPlay->EnergyBar)
	{
		CharacterToPlay->EnergyBar->SetHiddenInGame(false);
	}

	// 현재 재생 중인 모든 몽타주를 중지하여 Idle 애니메이션으로 복귀
	if (CharacterToPlay->GetMesh() && GetMesh()->GetAnimInstance())
	{
		CharacterToPlay->GetMesh()->GetAnimInstance()->StopAllMontages(0.f);
	}
}