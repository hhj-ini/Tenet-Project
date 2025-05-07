// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor/WTBush.h"
#include "Kismet/GameplayStatics.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Net/UnrealNetwork.h"
#include "Interface/WTPlayerStateInterface.h"
#include "Engine/OverlapResult.h"
#include "Game/WTPlayerState.h"
#include "Character/WTCharacterBase.h"
#include "WTIIN.h"


AWTBush::AWTBush()
{
	PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;   // 복제 허용
    bNetUseOwnerRelevancy = false;  // 소유자 기반 relevancy 사용 안 함
    bAlwaysRelevant = true;   // 언제나 클라이언트에 전파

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

    // 스켈레탈 매쉬 지정
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Script/Engine.StaticMesh'/Game/WTIIN/Model/Actor/SM_Bush.SM_Bush'"));
    if (MeshAsset.Succeeded())
    {
        BushMesh->SetStaticMesh(MeshAsset.Object);
        OverlapVolume->SetRelativeLocation(FVector(0.f, 0.f, 45.5f));
    }
}

void AWTBush::RevealForAttack(AWTCharacterBase* Attacker, float Duration)
{
    // 1) 즉시 리빌: 부쉬 반투명, 공격자 숨김 해제
    RevealBush(Attacker, 0.3f);
    HideCharacter(Attacker, /*bHide=*/ false);
    //MulticastRPCRevealBush(Attacker, 0.3f);
    //MulticastRPCHideCharacter(Attacker, /*bHide=*/ false);

    // 2) 기존 타이머 초기화 (리빌 타이머가 여러 번 겹쳐도 마지막만 유지)
    GetWorld()->GetTimerManager().ClearAllTimersForObject(this);

    // 3) 일정 시간 후 원상복귀
    FTimerHandle Handle;
    GetWorld()->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateLambda([this, Attacker]()
        {
            // 부쉬 불투명 복원, 공격자 다시 숨김
            RevealBush(Attacker, 1.0f);
            HideCharacter(Attacker, /*bHide=*/ true);
            //MulticastRPCRevealBush(Attacker, 1.0f);
            //MulticastRPCHideCharacter(Attacker, /*bHide=*/ true);
        }), Duration, false);
}

void AWTBush::RevealBush(AWTCharacterBase* Attacker, float NewOpacity)
{
    // 1) 공격자 팀
    bool bAttackerTeam = false;
    if (auto* PSI = Cast<IWTPlayerStateInterface>(Attacker->GetPlayerState()))
    {
        bAttackerTeam = PSI->GetTeam();
    }

    // 2) 이 클라이언트를 보는 플레이어 팀
    bool bViewerTeam = false;
    if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
    {
        if (auto* VPSI = Cast<IWTPlayerStateInterface>(PC->PlayerState))
        {
            bViewerTeam = VPSI->GetTeam();
        }
    }

    // 3) 팀이 다를 때만 투명도 적용
    if (bAttackerTeam != bViewerTeam)
    {
        if (DynamicMat)
        {
            DynamicMat->SetScalarParameterValue(TEXT("Opacity"), NewOpacity);
        }
    }
}

void AWTBush::HideCharacter(AWTCharacterBase* Char, bool bHide)
{
    // 각 클라이언트에서: 자신의 팀과 Char 팀이 다를 때만 숨김
    bool bCharTeam = false;
    if (IWTPlayerStateInterface* CSI = Cast<IWTPlayerStateInterface>(Char->GetPlayerState()))  // 숨기려는 캐릭터의 PlayerState
    {
        UE_LOG(LogTemp, Log, TEXT("CSI is Not null"));
        bCharTeam = CSI->GetTeam();
    }

    bool bViewerTeam = false;
    if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))    // 이 코드가 실행되는 로컬 컨트롤러
    {   // 로컬의 팀과 숨기려는 캐릭터의 팀 정보
        if (IWTPlayerStateInterface* VPSI = Cast<IWTPlayerStateInterface>(PC->PlayerState))
        {
            UE_LOG(LogTemp, Log, TEXT("VPSI is Not null"));
            bViewerTeam = VPSI->GetTeam();
        }
    }

    if (bCharTeam != bViewerTeam)
    {
        Char->SetActorHiddenInGame(bHide);
    }
    else
    {
        Char->SetActorHiddenInGame(false);  // 같은 팀은 항상 보이도록
    }
}

bool AWTBush::IsCharacterOverlapping(const AWTCharacterBase* Char) const
{
    return OverlapVolume->IsOverlappingActor(Char);   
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

    //if (GetNetMode() == ENetMode::NM_DedicatedServer)
    //{   // 서버에서는 실행하지 않도록 함. 
    //    return;
    //}
    
    for (int32 i = OverlappingCharacters.Num() - 1; i >= 0; --i)
    {
        UE_LOG(LogTemp, Log, TEXT("Local Role: %s"), Log_GetLocalRole);
        AWTCharacterBase* Char = OverlappingCharacters[i].Get();
        if (!Char) { OverlappingCharacters.RemoveAt(i); continue; }

        bool bInside = IsCapsuleFullyInside(Char);
        bool bProcessed = ProcessedCharacters.Contains(Char);

        // '적' 팀인 경우에만 완전 겹침 검사
        bool bCharTeam = Cast<IWTPlayerStateInterface>(Char->GetPlayerState())->GetTeam();
        bool bViewerTeam = false; // 서버 입장에선 무시.
        bool bFriendly = false; // 서버는 팀 구분 불필요.

        if (!bFriendly)
        {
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
    if (auto* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        // 1) 이 캐릭터가 “내 팀” 인지 확인
        bool bCharTeam = false;
        bool bLocalTeam = false;
        if (auto* CSI = Cast<IWTPlayerStateInterface>(Char->GetPlayerState()))
        {
            bCharTeam = CSI->GetTeam();
        }
        if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
        {
            if (auto* VPSI = Cast<IWTPlayerStateInterface>(PC->PlayerState)) 
            {
                bLocalTeam = VPSI->GetTeam();
            }
        }

        // 2) 우리팀(==) 이면 즉시 부쉬 반투명
        if (bCharTeam == bLocalTeam)
        {
            SetBushOpacity(0.3f);
        }

        // 3) 서버라면 Overlap 캐시 추가
        if (!HasAuthority())
        {
            OverlappingCharacters.AddUnique(Char);
        }
    }
}

void AWTBush::OnOverlapEnd(UPrimitiveComponent* /*Comp*/, AActor* OtherActor,
    UPrimitiveComponent* /*OtherComp*/, int32 /*Index*/)
{
    if (AWTCharacterBase* Char = Cast<AWTCharacterBase>(OtherActor))
    {
        // 1) 이 캐릭터가 "내 팀" 인지 확인
        bool bCharTeam = false;
        bool bLocalTeam = false;
        if (auto* CSI = Cast<IWTPlayerStateInterface>(Char->GetPlayerState()))
        {
            bCharTeam = CSI->GetTeam();
        }
        if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
        {
            if (auto* VPSI = Cast<IWTPlayerStateInterface>(PC->PlayerState))
            {
                bLocalTeam = VPSI->GetTeam();
            }
        }

        // 2) 우리팀(==) 이면 즉시 부쉬 원상복귀
        if (bCharTeam == bLocalTeam)
        {
            SetBushOpacity(1.0f);
        }

        // 3) 서버라면 캐시/Processed 처리
        if (!HasAuthority())
        {
            OverlappingCharacters.Remove(Char);
            if (ProcessedCharacters.Remove(Char) > 0) 
            {
                ApplyExit(Char);
            }
        }
    }
}

bool AWTBush::IsCapsuleFullyInside(AWTCharacterBase* Char) const
{
     // 1) 캡슐 컴포넌트 가져오기
    UCapsuleComponent* Cap = Char->FindComponentByClass<UCapsuleComponent>();
    if (!Cap) return false;

    // 2) 월드에서 Char의 캡슐과 겹치는 Bush들의 OverlapVolume을 찾기
    TArray<FOverlapResult> Overlaps;
    FCollisionQueryParams QP(TEXT("BushCluster"), false, Char);
    GetWorld()->OverlapMultiByObjectType(
        Overlaps,
        Cap->GetComponentLocation(),
        FQuat::Identity,
        FCollisionObjectQueryParams(ECC_WorldDynamic),
        FCollisionShape::MakeCapsule(Cap->GetScaledCapsuleRadius(), Cap->GetScaledCapsuleHalfHeight()),
        QP
    );

    // 3) Bush 오브젝트들만 골라서 그 Volume 모음
    TArray<UBoxComponent*> Boxes;
    for (auto& R : Overlaps)
    {
        if (auto* Box = Cast<UBoxComponent>(R.Component.Get()))
        {
            if (Box->GetOwner()->IsA<AWTBush>())
            {
                Boxes.Add(Box);
            }
        }
    }
    if (Boxes.Num() == 0) return false;

    // 4) 모든 Box의 AABB(2D) 합집합 구하기 
    float MinX = FLT_MAX, MinY = FLT_MAX;
    float MaxX = -FLT_MAX, MaxY = -FLT_MAX;
    for (auto* Box : Boxes)
    {
        FTransform T = Box->GetComponentTransform();
        FVector C    = T.GetLocation();
        FVector E    = Box->GetScaledBoxExtent();
        MinX = FMath::Min(MinX, C.X - E.X);
        MinY = FMath::Min(MinY, C.Y - E.Y);
        MaxX = FMath::Max(MaxX, C.X + E.X);
        MaxY = FMath::Max(MaxY, C.Y + E.Y);
    }

    // 5) 보정값(Margin) 적용 : 부쉬 틈새 보정
    constexpr float Margin = 5.0f;
    MinX -= Margin;
    MinY -= Margin;
    MaxX += Margin;
    MaxY += Margin;

    // 6) 캡슐 중심과 반지름으로 완전 포함 검사
    const FVector Center = Cap->GetComponentLocation();
    const float   R = Cap->GetScaledCapsuleRadius();
    bool bInX = (Center.X - R) >= MinX && (Center.X + R) <= MaxX;
    bool bInY = (Center.Y - R) >= MinY && (Center.Y + R) <= MaxY;

    // 디버그 로그
    UE_LOG(LogTemp, Log,
        TEXT("ClusterCheck(%s): Min=(%.1f,%.1f) Max=(%.1f,%.1f), Center=(%.1f,%.1f), R=%.1f -> X[%s] Y[%s]"),
        *Char->GetName(),
        MinX, MinY, MaxX, MaxY,
        Center.X, Center.Y, R,
        bInX?TEXT("OK"):TEXT("NO"), bInY?TEXT("OK"):TEXT("NO")
    );

    bool bResult = (bInX && bInY);
    UE_LOG(LogTemp, Log, TEXT("  => Cluster check result = %s"), bResult ? TEXT("TRUE") : TEXT("FALSE"));

    return bResult;
}

void AWTBush::SetBushOpacity(float NewOpacity)
{// 부시 투명도 설정.
    if (DynamicMat)
    {
        DynamicMat->SetScalarParameterValue(TEXT("Opacity"), NewOpacity);
    }
}

void AWTBush::ApplyEnter(AWTCharacterBase* Char)
{
    // 우리팀 투명도 처리(클라이언트용)
    if (Char->IsLocallyControlled())
    {
        SetBushOpacity(0.3f);
        //ClientRPCSetBushOpacity(0.3f);
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("NotLocalControl"));
        HideCharacter(Char, true);
    }
}

void AWTBush::ApplyExit(AWTCharacterBase* Char)
{
    if (Char->IsLocallyControlled())
    {
        SetBushOpacity(1.0f);
        //ClientRPCSetBushOpacity(1.0f);
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("NotLocalControl"));
        HideCharacter(Char, false);
    }
}

void AWTBush::ClientRPCSetBushOpacity_Implementation(float NewOpacity)
{// 부시 투명도 설정.
    if (DynamicMat)
    {
        DynamicMat->SetScalarParameterValue(TEXT("Opacity"), NewOpacity);
    }
}

void AWTBush::MulticastRPCHideCharacter_Implementation(AWTCharacterBase* Char, bool bHide)
{
    // 각 클라이언트에서: 자신의 팀과 Char 팀이 다를 때만 숨김
    bool bCharTeam = false;
    if (auto* CSI = Cast<IWTPlayerStateInterface>(Char->GetPlayerState()))
    {
        bCharTeam = CSI->GetTeam();
    }

    bool bViewerTeam = false;
    if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
    {
        if (auto* VPSI = Cast<IWTPlayerStateInterface>(PC->PlayerState))
        {
            bViewerTeam = VPSI->GetTeam();
        }
    }

    if (bCharTeam != bViewerTeam)
    {
        Char->SetActorHiddenInGame(bHide);
    }
    else
    { 
        Char->SetActorHiddenInGame(false);  // 같은 팀은 항상 보이도록
    }
}

void AWTBush::MulticastRPCSetBushOpacity_Implementation(float NewOpacity)
{
    if (DynamicMat)
    {
        DynamicMat->SetScalarParameterValue(TEXT("Opacity"), NewOpacity);
    }
}

void AWTBush::MulticastRPCRevealBush_Implementation(AWTCharacterBase* Attacker, float NewOpacity)
{
    // 1) 공격자 팀
    bool bAttackerTeam = false;
    if (auto* PSI = Cast<IWTPlayerStateInterface>(Attacker->GetPlayerState()))
    {
        bAttackerTeam = PSI->GetTeam();
    }

    // 2) 이 클라이언트를 보는 플레이어 팀
    bool bViewerTeam = false;
    if (auto* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
    {
        if (auto* VPSI = Cast<IWTPlayerStateInterface>(PC->PlayerState))
        {
            bViewerTeam = VPSI->GetTeam();
        }
    }

    // 3) 팀이 다를 때만 투명도 적용
    if (bAttackerTeam != bViewerTeam)
    {
        if (DynamicMat)
        {
            DynamicMat->SetScalarParameterValue(TEXT("Opacity"), NewOpacity);
        }
    }
}
