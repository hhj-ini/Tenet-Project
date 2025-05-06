// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBush.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Net/UnrealNetwork.h"
#include "Interface/WTPlayerStateInterface.h"
#include "Game/WTPlayerState.h"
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

void AWTBush::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    // 캐싱 배열(필요한 경우)
    DOREPLIFETIME(AWTBush, OverlappingCharacters);
    DOREPLIFETIME(AWTBush, ProcessedCharacters);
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

    // 서버 권한 여부와 상관없이 모든 OverlappingCharacters 검사
    for (int32 i = OverlappingCharacters.Num() - 1; i >= 0; --i)
    {
        AWTCharacterBase* Char = OverlappingCharacters[i].Get();
        if (!Char) { OverlappingCharacters.RemoveAt(i); continue; }

        // 팀 정보 가져오기
        bool bCharTeam = false;
        if (auto* PSI = Cast<IWTPlayerStateInterface>(Char->GetPlayerState()))
            bCharTeam = PSI->GetTeam();

        // 이 로컬 플레이어(뷰어)의 팀
        bool bLocalTeam = false;
        if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
            if (auto* ViewerPS = Cast<IWTPlayerStateInterface>(PC->PlayerState))
                bLocalTeam = ViewerPS->GetTeam();

        bool bInside = IsCapsuleFullyInside(Char);
        bool bProcessed = ProcessedCharacters.Contains(Char);
        bool bFriendly = (bCharTeam == bLocalTeam);

        if (bFriendly)
        {
            // 우리팀: OverlapBegin 에서 이미 처리되므로 Tick 에서는 무시
        }
        else
        {
            // 상대팀: "완전 겹침" 시에만 한 번만 Enter/Exit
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
}

void AWTBush::OnOverlapBegin(UPrimitiveComponent* /*Comp*/, AActor* OtherActor,
    UPrimitiveComponent* /*OtherComp*/, int32 /*Index*/,
    bool /*bSweep*/, const FHitResult& /*Hit*/)
{
    if (AWTCharacterBase* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        // 서버는 캐시만
        if (HasAuthority()) 
        {
            OverlappingCharacters.AddUnique(Char);
        }
        // 로컬 클라이언트에서는 즉시 반투명
        if (Char->IsLocallyControlled())
        {
            ClientRPCSetBushOpacity(0.3f);
        }
    }
}

void AWTBush::OnOverlapEnd(UPrimitiveComponent* /*Comp*/, AActor* OtherActor,
    UPrimitiveComponent* /*OtherComp*/, int32 /*Index*/)
{
    if (AWTCharacterBase* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        // 상대팀 처리용 캐시에서 빠져 있었으면 복원
        if (ProcessedCharacters.Remove(Char) > 0)
        {
            ApplyExit(Char);
        }
        
        // ★ 로컬 플레이어는 항상 복원 ★
        if (Char->IsLocallyControlled())
        {
            ClientRPCSetBushOpacity(1.0f);
        }
    }
}

bool AWTBush::IsCapsuleFullyInside(AWTCharacterBase* Char) const
{
    UCapsuleComponent* Cap = Char->FindComponentByClass<UCapsuleComponent>();
    if (!Cap) return false;
    const FTransform BoxTF = OverlapVolume->GetComponentTransform();
    const FVector    LocalPos = BoxTF.InverseTransformPosition(Cap->GetComponentLocation());
    const FVector    Extents = OverlapVolume->GetScaledBoxExtent();
    const float      R = Cap->GetScaledCapsuleRadius();
    const float      H = Cap->GetScaledCapsuleHalfHeight();

    return  FMath::Abs(LocalPos.X) + R <= Extents.X
        && FMath::Abs(LocalPos.Y) + R <= Extents.Y
        && FMath::Abs(LocalPos.Z) + H <= Extents.Z;
}

void AWTBush::ApplyEnter(AWTCharacterBase* Char)
{
    // 우리팀(클라이언트 자신) 투명도
    if (Char->IsLocallyControlled())
    {
        ClientRPCSetBushOpacity(0.3f);
    }
    else
    {
        // 상대팀은 숨김
        ServerRPCHideCharacter(Char, true);
    }
}

void AWTBush::ApplyExit(AWTCharacterBase* Char)
{
    if (Char->IsLocallyControlled())
    {
        ClientRPCSetBushOpacity(1.0f);
    }
    else
    {
        ServerRPCHideCharacter(Char, false);
    }
}

void AWTBush::ClientRPCSetBushOpacity_Implementation(float NewOpacity)
{
    if (DynamicMat)
    {
        DynamicMat->SetScalarParameterValue(TEXT("Opacity"), NewOpacity);
    }
}

void AWTBush::ServerRPCHideCharacter_Implementation(AWTCharacterBase* Char, bool bHide)
{
    // 각 클라이언트에서: 자신의 팀과 Char 팀이 다를 때만 숨김
    bool bCharTeam = false;
    if (auto* CSI = Cast<IWTPlayerStateInterface>(Char->GetPlayerState()))
        bCharTeam = CSI->GetTeam();

    bool bViewerTeam = false;
    if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
        if (auto* VPSI = Cast<IWTPlayerStateInterface>(PC->PlayerState))
            bViewerTeam = VPSI->GetTeam();

    if (bCharTeam != bViewerTeam)
        Char->SetActorHiddenInGame(bHide);
    else
        Char->SetActorHiddenInGame(false);  // 같은 팀은 항상 보이도록
}
