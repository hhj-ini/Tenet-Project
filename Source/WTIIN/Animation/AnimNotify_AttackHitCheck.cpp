// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation/AnimNotify_AttackHitCheck.h"
#include "Interface/WTAnimationAttackInterface.h"

void UAnimNotify_AttackHitCheck::Notify(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	Super::Notify(MeshComp, Animation, EventReference);

	if (MeshComp)
	{
		IWTAnimationAttackInterface* AttackPawn = Cast<IWTAnimationAttackInterface>(MeshComp->GetOwner());
		if (AttackPawn && MeshComp->GetOwner()->GetNetConnection())	// 시전한 클라이언트에서만 실행되게 함.
		{
			AttackPawn->AttackHitCheck();
		}
	}
}
