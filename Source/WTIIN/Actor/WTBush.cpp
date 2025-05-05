// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBush.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Character/WTCharacterBase.h"


AWTBush::AWTBush()
{
	PrimaryActorTick.bCanEverTick = true;

    // 1) 시각용 메쉬
    BushMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BushMesh"));
    RootComponent = BushMesh;
    BushMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    // 2) 통과 가능한 박스 볼륨
    OverlapVolume = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapVolume"));
    OverlapVolume->SetupAttachment(RootComponent);
    OverlapVolume->SetBoxExtent(FVector(45.f, 45.f, 45.f));
    OverlapVolume->SetCollisionObjectType(ECC_WorldDynamic);
    OverlapVolume->SetCollisionResponseToAllChannels(ECR_Overlap);
    OverlapVolume->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    OverlapVolume->SetGenerateOverlapEvents(true);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Script/Engine.StaticMesh'/Game/WTIIN/Model/Actor/SM_Bush.SM_Bush'"));
    if (MeshAsset.Succeeded())
    {
        BushMesh->SetStaticMesh(MeshAsset.Object);
        OverlapVolume->SetRelativeLocation(FVector(0.f, 0.f, 45.5f));
    }
}
void AWTBush::BeginPlay()
{
	Super::BeginPlay();

    // 머티리얼 다이내믹 인스턴스로 교체
    if (UMaterialInterface* Mat = BushMesh->GetMaterial(0))
    {
        DynamicMat = UMaterialInstanceDynamic::Create(Mat, this);
        BushMesh->SetMaterial(0, DynamicMat);
    }

    // Overlap 이벤트 바인딩
    OverlapVolume->OnComponentBeginOverlap.AddDynamic(this, &AWTBush::OnOverlapBegin);
    OverlapVolume->OnComponentEndOverlap.AddDynamic(this, &AWTBush::OnOverlapEnd);
}

void AWTBush::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 현재 Overlap 중인 캐릭터 순회
    for (int32 i = OverlappingCharacters.Num() - 1; i >= 0; --i)
    {
        AWTCharacterBase* Char = OverlappingCharacters[i].Get();
        if (!Char)
        {
            OverlappingCharacters.RemoveAt(i);
            continue;
        }

        bool bInside = IsCapsuleFullyInside(Char);
        bool bProcessed = ProcessedCharacters.Contains(Char);

        if (bInside && !bProcessed)
        {
            ApplyEnter(Char);
            ProcessedCharacters.Add(Char);
        }
        else if (!bInside && bProcessed)
        {
            ApplyExit(Char);
            ProcessedCharacters.Remove(Char);
        }
    }
}

void AWTBush::OnOverlapBegin(UPrimitiveComponent* /*Comp*/, AActor* OtherActor,
    UPrimitiveComponent* /*OtherComp*/, int32 /*Index*/,
    bool /*bSweep*/, const FHitResult& /*Hit*/)
{
    if (AWTCharacterBase* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        OverlappingCharacters.AddUnique(Char);
        // 완전 오버랩은 Tick에서 검사
    }
}

void AWTBush::OnOverlapEnd(UPrimitiveComponent* /*Comp*/, AActor* OtherActor,
    UPrimitiveComponent* /*OtherComp*/, int32 /*Index*/)
{
    if (AWTCharacterBase* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        OverlappingCharacters.Remove(Char);
        // 이미 처리된 캐릭터면 복원
        if (ProcessedCharacters.Remove(Char) > 0)
        {
            ApplyExit(Char);
        }
    }
}

bool AWTBush::IsCapsuleFullyInside(AWTCharacterBase* Char) const
{
    UCapsuleComponent* Capsule = Char->FindComponentByClass<UCapsuleComponent>();
    if (!Capsule) return false;

    // 박스의 로컬 변환으로 위치 변환
    const FTransform BoxTF = OverlapVolume->GetComponentTransform();
    const FVector  LocalPos = BoxTF.InverseTransformPosition(Capsule->GetComponentLocation());
    const FVector  BoxExtent = OverlapVolume->GetScaledBoxExtent();
    const float    Radius = Capsule->GetScaledCapsuleRadius();
    const float    HalfHeight = Capsule->GetScaledCapsuleHalfHeight();

    // X/Y는 반지름, Z는 HalfHeight 기준으로 검사
    if (FMath::Abs(LocalPos.X) + Radius > BoxExtent.X) return false;
    if (FMath::Abs(LocalPos.Y) + Radius > BoxExtent.Y) return false;
    if (FMath::Abs(LocalPos.Z) + HalfHeight > BoxExtent.Z) return false;

    return true;
}

void AWTBush::ApplyEnter(AWTCharacterBase* Char)
{
    // 내 캐릭터면 부쉬 투명도 조절
    if (Char->IsLocallyControlled() && DynamicMat)
    {
        DynamicMat->SetScalarParameterValue(TEXT("Opacity"), 0.5f);
    }
    // 적이면 캐릭터 숨기기 (팀원 처리 필요)
    else if (!Char->IsLocallyControlled())
    {
        Char->SetActorHiddenInGame(true);
    }
}

void AWTBush::ApplyExit(AWTCharacterBase* Char)
{
    // 내 캐릭터면 투명도 복원
    if (Char->IsLocallyControlled() && DynamicMat)
    {
        DynamicMat->SetScalarParameterValue(TEXT("Opacity"), 1.0f);
    }
    // 적이면 다시 보이게
    else if (!Char->IsLocallyControlled())
    {
        Char->SetActorHiddenInGame(false);
    }
}