// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/AnimNotify_AttackHitCheck.h"
#include "Interface/WTAnimationAttackInterface.h"

void UAnimNotify_AttackHitCheck::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (MeshComp)
	{
		APawn* OwnerPawn = Cast<APawn>(MeshComp->GetOwner());
		if (OwnerPawn && OwnerPawn->IsLocallyControlled())	// 공격을 시전한게 본인인지 확인.
		{
			IWTAnimationAttackInterface* AttackPawn = Cast<IWTAnimationAttackInterface>(MeshComp->GetOwner());
			if (AttackPawn)
			{
				AttackPawn->AttackHitCheck();
			}
		}
	}
}
