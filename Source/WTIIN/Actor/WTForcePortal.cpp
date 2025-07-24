// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTForcePortal.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Physics/WTCollision.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Character/WTCharacterBase.h"
#include "Interface/WTPlayerStateInterface.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerState.h"

AWTForcePortal::AWTForcePortal()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// BoxComponent를 생성하고 루트 컴포넌트로 설정
	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	BoxComponent->SetupAttachment(RootComponent);
	const FVector BoxExtent = FVector(25.f, 25.f, 80.f);
	BoxComponent->SetBoxExtent(BoxExtent);
	BoxComponent->SetRelativeLocation(FVector(0.f, 0.f, BoxExtent.Z));
	BoxComponent->SetHiddenInGame(true); // 디버그용으로 보이게 하려면 false로 설정

	// Mesh 컴포넌트 생성 및 BoxComponent에 부착
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComp->SetupAttachment(RootComponent);
	MeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 포탈 스칼레탈 메쉬 로드 및 적용
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Script/Engine.StaticMesh'/Game/WTIIN/Model/Player/Portal.Portal'"));
	if (MeshAsset.Succeeded())
	{
		MeshComp->SetStaticMesh(MeshAsset.Object);
		MeshComp->SetRelativeRotation(FRotator(0.f, 90.f, 0.f));
	}

	// 사운드
	static ConstructorHelpers::FObjectFinder<USoundBase> PortalDestroySoundRef(TEXT("/Game/WTIIN/Sound/Character/Force/Force_SkillBreak.Force_SkillBreak"));
	if (PortalDestroySoundRef.Succeeded())
	{
		PortalDestroySound = PortalDestroySoundRef.Object;
	}

	static ConstructorHelpers::FObjectFinder<USoundBase> PortalTeleportSoundRef(TEXT("/Game/WTIIN/Sound/Character/Force/Force_SkillWarp.Force_SkillWarp"));
	if (PortalTeleportSoundRef.Succeeded())
	{
		PortalDestroySound = PortalTeleportSoundRef.Object;
	}

	// 피해 관련 변수 초기화
	DamageCount = 0;
	MaxDamage = 4;

	bReplicates = true;
}

void AWTForcePortal::BeginPlay()
{
	Super::BeginPlay();

	// 팀별 콜리전 프리셋 적용 위해 플레이어 스테이트에서 팀 정보 가져오기.
	ACharacter* PortalOwnerCharacter = Cast<ACharacter>(GetOwner());
	if (PortalOwnerCharacter)
	{
		APlayerState* OwnerPlayerState = PortalOwnerCharacter->GetPlayerState();
		UE_LOG(LogTemp, Log, TEXT("GetPS"));
		if (OwnerPlayerState)
		{
			IWTPlayerStateInterface* OwnerWTPlayerState = Cast<IWTPlayerStateInterface>(OwnerPlayerState);
			if (OwnerWTPlayerState->GetTeam() == 0)
			{
				BoxComponent->SetCollisionProfileName(CPROFILE_WTREDPORTAL);
				UE_LOG(LogTemp, Log, TEXT("RedPortal"));
			}
			else 
			{
				BoxComponent->SetCollisionProfileName(CPROFILE_WTBLUEPORTAL);
				UE_LOG(LogTemp, Log, TEXT("BluePortal"));
			}
		}
	}
	BoxComponent->SetCollisionResponseToChannel(CCHANNEL_WTBLOCKCHANNEL, ECR_Overlap);

	// 오버랩 이벤트 바인딩
	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &AWTForcePortal::OnOverlapBegin);
	BoxComponent->OnComponentEndOverlap.AddDynamic(this, &AWTForcePortal::OnOverlapEnd);
}

void AWTForcePortal::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	PlayPortalDestroySound();
	Super::EndPlay(EndPlayReason);
}

void AWTForcePortal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

float AWTForcePortal::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	// 피해를 받았을 때마다 DamageCount 증가 (실제 피해 수치와 무관)
	DamageCount++;
	UE_LOG(LogTemp, Log, TEXT("Portal received damage. DamageCount: %d"), DamageCount);

	// 최대 피해 횟수를 넘으면 파괴
	if (DamageCount >= MaxDamage)
	{
		UE_LOG(LogTemp, Log, TEXT("Portal destroyed after receiving %d damage events."), DamageCount);
		Destroy();
	}

	// 여기서는 실제 적용된 피해 수치 반환 (필요하다면 DamageAmount를 조절할 수 있음)
	return DamageAmount;
}

void AWTForcePortal::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		AWTCharacterBase* TeleportCharacter = Cast<AWTCharacterBase>(OtherActor);
		if (TeleportCharacter)
		{
			// 텔레포트 함수 호출 (각 캐릭터 클래스에서 구현 혹은 오버라이드)
			UE_LOG(LogTemp, Log, TEXT("OnOverlapBegin: Overlap detected with actor: %s / Net Mode : %d"), *OtherActor->GetName(), GetNetMode());
			TeleportCharacter->TeleportThroughPortal(this);
		}
	}
}

void AWTForcePortal::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor)
	{
		UE_LOG(LogTemp, Log, TEXT("OnOverlapEnd: Overlap ended with actor: %s"), *OtherActor->GetName());
		// 텔레포트 쿨타임 타이머가 이미 작동 중이므로, 여기서는 ResetTeleport()를 호출하지 않습니다.
		// (쿨타임 타이머는 TeleportThroughPortal()에서 5초 후에 호출되어 bCanTeleport를 재설정합니다.)
	}
}

void AWTForcePortal::PlayPortalDestroySound()
{
	if (PortalDestroySound)
	{
		UGameplayStatics::PlaySound2D(this, PortalDestroySound);
	}
}

void AWTForcePortal::PlayPortalTeleportSound()
{
	if (PortalTeleportSound)
	{
		UGameplayStatics::PlaySound2D(this, PortalTeleportSound);
	}
}
