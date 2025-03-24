// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTForcePortal.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Physics/WTCollision.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Character/WTCharacterBase.h"

AWTForcePortal::AWTForcePortal()
{
	PrimaryActorTick.bCanEverTick = false;

	// 1. 메쉬 컴포넌트 생성 및 루트로 설정
	PortalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortalMesh"));
	RootComponent = PortalMesh;

	// 2. 기본 큐브 메쉬 로드 및 0.5 스케일 적용 (50cm 크기)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		PortalMesh->SetStaticMesh(CubeMesh.Object);
		PortalMesh->SetWorldScale3D(FVector(0.5f));
	}

	// 3. 메쉬 충돌 비활성화
	PortalMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PortalMesh->SetCollisionResponseToAllChannels(ECR_Ignore);

	// 4. 메쉬 피벗이 중앙이므로, Z축 25cm 올림 (포탈 하단이 원점과 일치)
	PortalMesh->SetRelativeLocation(FVector(0.f, 0.f, 25.f));

	// 5. 오버랩 감지를 위한 박스 컴포넌트 생성 및 메쉬의 바운드에 맞게 설정
	OverlapComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapComponent"));
	OverlapComponent->SetupAttachment(RootComponent);
	// 메쉬가 50cm 크기이므로 half-extent는 (25,25,25)
	OverlapComponent->SetBoxExtent(FVector(25.f, 25.f, 255.f));
	// 충돌은 오버랩 전용으로 설정
	OverlapComponent->SetCollisionProfileName(CPROFILE_WTPORTAL);


	// 6. 오버랩 이벤트 바인딩
	OverlapComponent->OnComponentBeginOverlap.AddDynamic(this, &AWTForcePortal::OnOverlapBegin);
	OverlapComponent->OnComponentEndOverlap.AddDynamic(this, &AWTForcePortal::OnOverlapEnd);

	// 7. 피해 관련 변수 초기화
	DamageCount = 0;
	MaxDamage = 4;
}

void AWTForcePortal::BeginPlay()
{
	Super::BeginPlay();

	FVector NewLocation = GetActorLocation();
	NewLocation.Z = 25.f;
	SetActorLocation(NewLocation);\

	// 충돌 영역 디버그 박스
	if (GetWorld() && OverlapComponent)
	{
		DrawDebugBox(GetWorld(),
			OverlapComponent->GetComponentLocation(),
			OverlapComponent->GetScaledBoxExtent(),
			OverlapComponent->GetComponentQuat(),
			FColor::Green,
			false,    // 영구적이지 않게, 지속시간을 지정할 수 있음
			100.0f,    // 디폴트 지속 시간 (Tick마다 갱신됨)
			0,        // 우선순위
			2.0f);    // 선 두께
	}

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
	if (OtherActor)
	{
		UE_LOG(LogTemp, Log, TEXT("OnOverlapBegin: Overlap detected with actor: %s"), *OtherActor->GetName());
	}

	if (OtherActor && OtherActor != this)
	{
		AWTCharacterBase* TeleportCharacter = Cast<AWTCharacterBase>(OtherActor);
		if (TeleportCharacter)
		{
			// 텔레포트 함수 호출 (각 캐릭터 클래스에서 구현 혹은 오버라이드)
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