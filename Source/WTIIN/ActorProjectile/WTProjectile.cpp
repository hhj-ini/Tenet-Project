

#include "ActorProjectile/WTProjectile.h"
#include "Actor/WTForcePortal.h"
#include "Engine/DamageEvents.h"
#include "Kismet/GameplayStatics.h"
#include "Physics/WTCollision.h"
#include "Interface/WTProjectileInterface.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "Interface/WTPlayerStateInterface.h"
#include "GameFramework/PlayerState.h"
#include "GameFramework/Character.h"

AWTProjectile::AWTProjectile()
{
    PrimaryActorTick.bCanEverTick = true;

    // 충돌 처리를 위한 Sphere 컴포넌트를 생성하고 루트로 설정
    ProjectileSphere = CreateDefaultSubobject<USphereComponent>(TEXT("ProjectileSphere"));
    RootComponent = ProjectileSphere;
    ProjectileSphere->InitSphereRadius(15.f);
    

    // 시각적 표현을 위한 Static Mesh 컴포넌트를 생성하고 Sphere에 부착
    ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
    ProjectileMesh->SetupAttachment(RootComponent);

    // 충돌은 Sphere에서 처리하므로 Mesh는 충돌 비활성화
    ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // 필요에 따라 기본 Mesh 에셋을 지정하거나, 에디터에서 할당
    static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (DefaultMesh.Succeeded())
    {
        ProjectileMesh->SetStaticMesh(DefaultMesh.Object);
        ProjectileMesh->SetRelativeScale3D(FVector(0.3f));
    }

    InitialVelocity = FVector::ZeroVector;

    bReplicates = true;

    ProjectileSpeed = 1000.0f;
}

void AWTProjectile::BeginPlay()
{
    Super::BeginPlay();

    AActor* MyOwner = GetOwner();
    if (MyOwner)
    {
        ProjectileSphere->IgnoreActorWhenMoving(MyOwner, true);
    }

    // 기본 충돌 설정
    ACharacter* PjOwnerCharacter = Cast<ACharacter>(GetOwner());
    if (PjOwnerCharacter)
    {
        APlayerState* OwnerPlayerState = PjOwnerCharacter->GetPlayerState();
        UE_LOG(LogTemp, Log, TEXT("GetPS"));
        if (OwnerPlayerState)
        {
            IWTPlayerStateInterface* OwnerWTPlayerState = Cast<IWTPlayerStateInterface>(OwnerPlayerState);
            UE_LOG(LogTemp, Log, TEXT("CastingPS"));
            if (OwnerWTPlayerState->GetTeam() == 0)
            {
                ProjectileSphere->SetCollisionProfileName(CPROFILE_WTREDPROJECTILE);
                ProjectileSphere->SetCollisionObjectType(CCHANNEL_WTREDPROJECTILECHANNEL);
                ProjectileSphere->SetCollisionObjectType(ECC_GameTraceChannel7);
                UE_LOG(LogTemp, Log, TEXT("RedProjectile"));
                UE_LOG(LogTemp, Warning, TEXT("Collision Preset: %s"), *ProjectileSphere->GetCollisionProfileName().ToString());
                UE_LOG(LogTemp, Warning, TEXT("Projectile Object Type: %d"), (int32)ProjectileSphere->GetCollisionObjectType());
            }
            else if (OwnerWTPlayerState->GetTeam() == 1)
            {
                ProjectileSphere->SetCollisionProfileName(CPROFILE_WTBLUEPROJECTILE);
                ProjectileSphere->SetCollisionObjectType(CCHANNEL_WTBLUEPROJECTILECHANNEL);
                ProjectileSphere->SetCollisionObjectType(ECC_GameTraceChannel8);
                UE_LOG(LogTemp, Log, TEXT("BlueProjectile"));
                UE_LOG(LogTemp, Warning, TEXT("Collision Preset: %s"), *ProjectileSphere->GetCollisionProfileName().ToString());
                UE_LOG(LogTemp, Warning, TEXT("Projectile Object Type: %d"), (int32)ProjectileSphere->GetCollisionObjectType());
            }
        }
    }
    ProjectileSphere->OnComponentHit.AddDynamic(this, &AWTProjectile::OnHit);

    InitialLocation = GetActorLocation();

    UE_LOG(LogTemp, Warning, TEXT("Projectile Spawned"));
}

void AWTProjectile::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 기본 클래스에서는 이동 로직을 구현하지 않고,
    // 파생 클래스에서 Tick()을 오버라이드하여 이동을 구현하도록 합니다.
    CheckMovedDistance();
}

void AWTProjectile::SetMaxRange(float Range)
{
    MaxRange = Range;
    UE_LOG(LogTemp, Warning, TEXT("Projectile Range: %f"), MaxRange);
}

void AWTProjectile::SetDamage(float Damage)
{
    ProjDamage = Damage;
    UE_LOG(LogTemp, Warning, TEXT("Projectile Damage: %f"), ProjDamage);
}


void AWTProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    // 이미 충돌이 처리되었다면 무시
    if (bHasHit)
    {
        return;
    }
    bHasHit = true;

    if (GetNetMode() != ENetMode::NM_Client)
    {
        UE_LOG(LogTemp, Warning, TEXT("Projectile OnHit called: HitComp=%s, OtherActor=%s, OtherComp=%s, NormalImpulse=%s, Hit.Location=%s"),
            *GetNameSafe(HitComp),
            *GetNameSafe(OtherActor),
            *GetNameSafe(OtherComp),
            *NormalImpulse.ToString(),
            *Hit.Location.ToString());

        UE_LOG(LogTemp, Warning, TEXT("Channel: %d"), ProjectileSphere->GetCollisionObjectType());

        AActor* MyOwner = GetOwner();
        // MyOwner가 null인 경우에도 안전하게 처리
        if (!OtherActor || OtherActor == this || (MyOwner && OtherActor == MyOwner))
        {
            UE_LOG(LogTemp, Warning, TEXT("Projectile OnHit ignored due to invalid OtherActor"));
            return;
        }

        UE_LOG(LogTemp, Warning, TEXT("Projectile Hit Something: %s, Channel: %d"),
            *OtherActor->GetName(),
            (int32)OtherComp->GetCollisionObjectType());

        UE_LOG(LogTemp, Warning, TEXT("OtherComp's Response to RedProjectile: %d"),
            (int32)OtherComp->GetCollisionResponseToChannel(ECC_GameTraceChannel7));
        //ECC_GameTraceChannel5


        // 포탈에 충돌한 경우
        if (AWTForcePortal* Portal = Cast<AWTForcePortal>(OtherActor))
        {
            FDamageEvent DamageEvent;
            // MyOwner가 있을 경우에만 InstigatorController를 가져옵니다.
            AController* InstigatorController = MyOwner ? MyOwner->GetInstigatorController() : nullptr;
            UE_LOG(LogTemp, Warning, TEXT("Projectile hit a portal: %s"), *Portal->GetName());
            Portal->TakeDamage(ProjDamage, DamageEvent, InstigatorController, this);
        }
        // 적 캐릭터 등 다른 대상에 충돌한 경우
        else if (UWTCharacterStatComponent* StatComp = OtherActor->FindComponentByClass<UWTCharacterStatComponent>())
        {
            UE_LOG(LogTemp, Warning, TEXT("Projectile hit an actor with StatComp: %s"), *OtherActor->GetName());

            APawn* ProjectileOwner = Cast<APawn>(MyOwner);
            AController* CauserController = ProjectileOwner->GetController();
            UGameplayStatics::ApplyDamage(OtherActor, ProjDamage, CauserController, ProjectileOwner, UDamageType::StaticClass());
        }

        UE_LOG(LogTemp, Warning, TEXT("Projectile is being destroyed after OnHit"));
        Destroy();
    }
}

void AWTProjectile::CheckMovedDistance()
{
    float MovedDistance = FVector::Dist(InitialLocation, GetActorLocation());
    if (MovedDistance >= MaxRange)
    {
        Destroy();
    }
}

void AWTProjectile::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AWTProjectile, ProjectileSpeed);
}