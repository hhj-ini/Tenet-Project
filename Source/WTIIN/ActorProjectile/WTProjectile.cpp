

#include "ActorProjectile/WTProjectile.h"
#include "Kismet/GameplayStatics.h"
#include "Interface/WTProjectileInterface.h"
#include "CharacterStat/WTCharacterStatComponent.h"
#include "Components/SphereComponent.h"

AWTProjectile::AWTProjectile()
{
    PrimaryActorTick.bCanEverTick = true;

    // 충돌 처리를 위한 Sphere 컴포넌트를 생성하고 루트로 설정
    ProjectileSphere = CreateDefaultSubobject<USphereComponent>(TEXT("ProjectileSphere"));
    RootComponent = ProjectileSphere;
    ProjectileSphere->InitSphereRadius(15.f);

    // 기본 충돌 설정
    ProjectileSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    ProjectileSphere->SetCollisionProfileName(TEXT("BlockAll"));
    //ProjectileSphere->SetCollisionProfileName(TEXT("Projectile"));
    ProjectileSphere->SetNotifyRigidBodyCollision(true);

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

    ProjectileSphere->OnComponentHit.AddDynamic(this, &AWTProjectile::OnHit);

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

void AWTProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{

    AActor* MyOwner = GetOwner();
    UE_LOG(LogTemp, Warning, TEXT("OnHit Authority: %s"), HasAuthority() ? TEXT("Server") : TEXT("Client"));

    if (MyOwner)
    {
        UE_LOG(LogTemp, Warning, TEXT("OnHit: Projectile Owner: %s, Hit Actor: %s"), *MyOwner->GetName(), *OtherActor->GetName());
    }

    if (OtherActor && OtherActor != this && OtherActor != MyOwner)
    {
        if (UWTCharacterStatComponent* StatComp = OtherActor->FindComponentByClass<UWTCharacterStatComponent>())
        {
            StatComp->ApplyDamage(ProjDamage);
        }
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
