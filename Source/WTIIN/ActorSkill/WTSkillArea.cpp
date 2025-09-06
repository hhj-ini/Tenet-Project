// WTSkillArea.cpp
#include "WTSkillArea.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Character.h"
#include "Engine/Engine.h"
#include "Components/PrimitiveComponent.h"
#include "Physics/WTCollision.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "CharacterPlayable/WTCharacterTabi.h"

// 모든 효과 스킬들
#include "ActorSkill/WTFreezeSkillEffect.h"
#include "ActorSkill/WTProjectileSpeedSkillEffect.h"
#include "ActorSkill/WTRegressionSkillEffect.h"
#include "ActorSkill/WTResurrectionSkillEffect.h"
#include "ActorSkill/WTSigAttackEffect.h"

#include "WTIIN.h"	// 로그 확인용

#include "Player/WTPlayerController.h"

AWTSkillArea::AWTSkillArea()
{
	PrimaryActorTick.bCanEverTick = true;
	
	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	CollisionComponent->InitSphereRadius(300.f);
	CollisionComponent->SetCollisionProfileName(CPROFILE_WTSKILLAREA);
	RootComponent = CollisionComponent;
	CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &AWTSkillArea::OnOverlapBegin);
	CollisionComponent->OnComponentEndOverlap.AddDynamic(this, &AWTSkillArea::OnOverlapEnd);
	
	// 생성자에서 Collision 끄기 - 지연 감지를 위함
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Visual Sphere (Server 제외)
	if (GetNetMode() != ENetMode::NM_DedicatedServer)
	{
		// Basic Mesh Setting
		BaseVisualComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseVisualComponent"));
		BaseVisualComponent->SetupAttachment(RootComponent);
		BaseVisualComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		BaseVisualComponent->SetVisibility(false);
		static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
		if (SphereMesh.Succeeded())
		{
			BaseVisualComponent->SetStaticMesh(SphereMesh.Object);
		}
	}

	// 전역적으로 모든 효과 클래스를 등록
	if (SkillEffectClasses.Num() == 0)
	{
		SkillEffectClasses.Add(UWTFreezeSkillEffect::StaticClass());
		SkillEffectClasses.Add(UWTRegressionSkillEffect::StaticClass());
		SkillEffectClasses.Add(UWTResurrectionSkillEffect::StaticClass());
		SkillEffectClasses.Add(UWTProjectileSpeedSkillEffect::StaticClass());
		SkillEffectClasses.Add(UWTSigAttackEffect::StaticClass());
	}

	// 머터리얼 인스턴스 등록
	static ConstructorHelpers::FObjectFinder<UMaterialInstance> SkillAreaMaterial(TEXT("/Game/WTIIN/MaterialLibrary/MI_SkillArea"));

	// Niagara System 로드
	static ConstructorHelpers::FObjectFinder<UNiagaraSystem> NiagaraSys(TEXT("/Game/WTIIN/Shield/Effects/NS_Shield.NS_Shield"));
	if (NiagaraSys.Succeeded())
	{
		SkillNiagaraSystem = NiagaraSys.Object;
	}
	SkillNiagaraComponent = CreateDefaultSubobject<UNiagaraComponent>(TEXT("SkillNiagaraComponent"));
	SkillNiagaraComponent->SetupAttachment(RootComponent);
	SkillNiagaraComponent->SetAsset(SkillNiagaraSystem);
	SkillNiagaraComponent->bAutoActivate = false;

	// Default Settings
	SkillRadius = 300.f;
	LifeTime = 5.f;
	EffectType = "None";
	bDebugEnabled = true;
}

void AWTSkillArea::BeginPlay()
{
	Super::BeginPlay();

	// 영역 생성 후 짧은 지연을 준 뒤 겹치는 액터들을 체크합니다.
	if (GetNetMode() != ENetMode::NM_Client)
	{
		FTimerHandle DelayHandle;
		GetWorldTimerManager().SetTimer(DelayHandle, [this]()
			{
				TArray<AActor*> OverlappingActors;
				CollisionComponent->GetOverlappingActors(OverlappingActors);

				for (AActor* Actor : OverlappingActors)
				{
					// 스킬 사용자는 효과 적용 대상에서 제외
					if (Actor && Actor != SkillOwner)
					{
						DetectedActors.Add(Actor);
						for (UWTSkillStatusEffect* Effect : SkillEffects)
						{
							if (Effect)
							{
								Effect->ApplyEffect(Actor);
							}
						}
					}
				}
			}, 0.1f, false);
	}

	if (bDebugEnabled)
	{
		GetWorldTimerManager().SetTimer(PlayerDetectionTimer, this, &AWTSkillArea::PrintDetectedPlayers, 1.0f, true);
	}
}

void AWTSkillArea::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 영역에 있는 모든 액터에 대해, 등록된 모든 효과를 매 프레임 실행
	for (AActor* Actor : DetectedActors)
	{
		for (UWTSkillStatusEffect* Effect : SkillEffects)
		{
			if (Effect)
			{
				Effect->TickEffect(Actor, DeltaTime, GetOwner());
			}
		}
	}
}

void AWTSkillArea::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	GetWorldTimerManager().ClearTimer(PlayerDetectionTimer);
}

void AWTSkillArea::PrintDetectedPlayers()
{
	/*if (HasAuthority())
	{
		DetectionCount++;
		TArray<AActor*> ActorsToRemove;

		FString DetectedList;
		for (AActor* Actor : DetectedActors)
		{
			if (!IsValid(Actor))
			{
				ActorsToRemove.Add(Actor);
			}
			else
			{
				DetectedList += Actor->GetName() + TEXT(", ");
			}
		}
		for (AActor* Actor : ActorsToRemove)
		{
			DetectedActors.Remove(Actor);
		}

		if (bDebugEnabled && GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 1.1f, FColor::Green,
				FString::Printf(TEXT("[%d] Detected Players: %s"), DetectionCount, *DetectedList));
		}
	}*/
}

void AWTSkillArea::SetSkillEffectClasses(const TArray<TSubclassOf<UWTSkillStatusEffect>>& NewClasses)
{
	SkillEffectClasses = NewClasses;
}

void AWTSkillArea::InitializeSkillArea(AActor* InOwner, UMaterialInstance* BaseMaterial, float InSkillRadius, float InLifeTime, FName InEffectType)
{
	SkillOwner = InOwner;
	SkillRadius = InSkillRadius;
	LifeTime = InLifeTime;
	EffectType = InEffectType;

	UE_LOG(LogTemp, Log, TEXT("InitializeSkillArea - Effect Type: %s"), *EffectType.ToString());
	// 지연 감지를 위해 Collision 키기
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	SetLifeSpan(LifeTime);

	float ScaleFactor = SkillRadius / 50.f;
	if (GetNetMode() != ENetMode::NM_Client)
	{	// 넷모드가 클라이언트가 아닌 연습모드와 넷모드가 데디서버인 환경에서 실행되어야 하는 구문
		CollisionComponent->SetSphereRadius(SkillRadius);

		// SkillEffectClasses에 미리 저장된 모든 효과 클래스 중에서 원하는 효과를 찾음.
		TSubclassOf<UWTSkillStatusEffect> SelectedEffectClass = nullptr;
		for (TSubclassOf<UWTSkillStatusEffect> EffectClass : SkillEffectClasses)
		{
			if (EffectClass)
			{
				// GetDefaultObject()를 통해 기본 객체에서 효과 타입을 얻음
				UWTSkillStatusEffect* DefaultEffect = EffectClass.GetDefaultObject();
				if (DefaultEffect && DefaultEffect->GetEffectType() == InEffectType)
				{
					SelectedEffectClass = EffectClass;
					break;
				}
			}
		}

		// 만약 원하는 효과가 없다면 기본 효과(예: Freeze)를 사용
		if (!SelectedEffectClass)
		{	
			UE_LOG(LogTemp, Log, TEXT("Can't find correct SkillEffect Name!"));
			SelectedEffectClass = UWTFreezeSkillEffect::StaticClass();
		}

		// 선택된 효과 클래스로 인스턴스 생성
		UWTSkillStatusEffect* EffectInstance = NewObject<UWTSkillStatusEffect>(this, SelectedEffectClass);
		if (EffectInstance)
		{
			SkillEffects.Add(EffectInstance);
		}

		if (bDebugEnabled && GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Blue,
				FString::Printf(TEXT("Skill Area Initialized: Radius = %.2f, LifeTime = %.2f, Effect = %s"), SkillRadius, LifeTime, *InEffectType.ToString()));
		}
	}

	if (GetNetMode() != ENetMode::NM_DedicatedServer)
	{	// 시각적인 부분은 데디를 제외한 모드에서 실행되어야 함
		if (BaseMaterial)
		{
			// 1) 크기 조절
			BaseVisualComponent->SetWorldScale3D(FVector(ScaleFactor));
			// 2) 머터리얼 인스턴스 생성 & 세팅
			DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, this);
			BaseVisualComponent->SetMaterial(0, DynamicMaterial);

			//FLinearColor LightGreen(0.6f, 1.0f, 0.6f, 1.0f);

			static const TMap<FName, FLinearColor> ColorMap = {
			{ FName("Freeze"),			FLinearColor::Blue      },
			{ FName("DoT"),				FLinearColor::Green     },
			{ FName("Regression"),		FLinearColor::Red       },
			{ FName("Resurrection"),	FLinearColor::Yellow    },
			{ FName("ProjectileSpeed"), FLinearColor::Green     },
			};

			// 3) 해당 타입이 매핑에 있으면 BaseColor 파라미터만 설정
			if (const FLinearColor* FoundColor = ColorMap.Find(EffectType))
			{
				DynamicMaterial->SetVectorParameterValue(FName("BaseColor"), *FoundColor);
				SphereColor1 = *FoundColor;
			}
		}

		// Niagara User Parameters 설정
		if (SkillNiagaraComponent)
		{
			SkillNiagaraComponent->SetVariableLinearColor(FName("SphereColor1"), SphereColor1);
			SkillNiagaraComponent->SetVariableLinearColor(FName("SphereColor2"), SphereColor2);
			SkillNiagaraComponent->SetVariableFloat(FName("SphereSize"), SkillRadius);
			SkillNiagaraComponent->SetVariableFloat(FName("SphereLifeTime"), LifeTime);
			SkillNiagaraComponent->Activate(true);
		}
	}
}

void AWTSkillArea::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	// 스킬 사용자는 제외합니다.
	if (OtherActor == GetOwner())
	{
		return;
	}

	if (GetNetMode() != ENetMode::NM_Client)
	{	// 넷모드가 클라이언트가 아닌 연습모드와 넷모드가 데디서버인 환경에서 실행되어야 하는 구문
		DetectedActors.Add(OtherActor);

		// 영역에 들어온 대상에 대해 모든 효과를 적용합니다.
		for (UWTSkillStatusEffect* Effect : SkillEffects)
		{
			if (Effect)
			{
				Effect->ApplyEffect(OtherActor);
			}
		}

		if (bDebugEnabled && GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow,
				FString::Printf(TEXT("%s entered the skill area."), *OtherActor->GetName()));
			UE_LOG(LogTemp, Log, TEXT("%s %s"), *OtherActor->GetName(), TEXT("entered the skill area."));
		}
	}

	if (GetNetMode() != ENetMode::NM_DedicatedServer)
	{	// 시각적인 부분은 데디를 제외한 모드에서 실행되어야 함
		if (!Cast<AWTCharacterTabi>(GetOwner()))
		{
			return;
		}

		if (ACharacter* CharPlayer = Cast<ACharacter>(OtherActor))
		{
			if (AWTPlayerController* PC = Cast<AWTPlayerController>(CharPlayer->GetController()))
			{
				if (PC->IsLocalController())
				{
					PC->SetAttackWidgetInput(false);
					PC->SetSkillWidgetInput(false);
					PC->SetMoveWidgetInput(false);

					if (auto* WTChar = Cast<AWTCharacterBase>(CharPlayer))
					{
						WTChar->SetForceAttackUIDisabled(true);
					}

					return;
				}
			}
		}
	}
}


void AWTSkillArea::OnOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (GetNetMode() != ENetMode::NM_Client)
	{	// 넷모드가 클라이언트가 아닌 연습모드와 넷모드가 데디서버인 환경에서 실행되어야 하는 구문		
		// 스킬 사용자는 제거 시에도 무시합니다.
		if (OtherActor == SkillOwner)
		{
			return;
		}

		DetectedActors.Remove(OtherActor);

		// 영역을 벗어나는 대상에 대해 모든 효과를 제거합니다.
		for (UWTSkillStatusEffect* Effect : SkillEffects)
		{
			if (Effect)
			{
				Effect->RemoveEffect(OtherActor);
			}
		}

		if (bDebugEnabled && GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Yellow,
				FString::Printf(TEXT("%s left the skill area."), *OtherActor->GetName()));
			UE_LOG(LogTemp, Log, TEXT("%s %s"), *OtherActor->GetName(), TEXT("left the skill area."));
		}
	}

	if (GetNetMode() != ENetMode::NM_DedicatedServer)
	{	// 시각적인 부분은 데디를 제외한 모드에서 실행되어야 함
		if (Cast<AWTCharacterTabi>(GetOwner()))
		{
			UE_LOG(LogTemp, Log, TEXT("FreezeCompare - Effect Type: %s"), *EffectType.ToString());
			if (ACharacter* CharPlayer = Cast<ACharacter>(OtherActor))
			{
				if (AWTPlayerController* PC = Cast<AWTPlayerController>(CharPlayer->GetController()))
				{
					if (PC->IsLocalController())
					{
						PC->SetAttackWidgetInput(true);
						PC->SetSkillWidgetInput(true);
						PC->SetMoveWidgetInput(true);

						if (auto* WTChar = Cast<AWTCharacterBase>(CharPlayer))
						{
							WTChar->SetForceAttackUIDisabled(false);
						}

						return;
					}
				}
			}
		}
	}
}