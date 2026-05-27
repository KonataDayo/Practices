// Fill out your copyright notice in the Description page of Project Settings.


#include "SBTTask_RangedAttack.h"
#include "AIController.h"
#include "GameFramework/Character.h"
#include "BrainComponent.h"
#include "GameFramework/Actor.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/KismetMathLibrary.h"

EBTNodeResult::Type USBTTask_RangedAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	AAIController* MyAIControlelr = OwnerComp.GetAIOwner();
	if (ensure(MyAIControlelr))
	{
		ACharacter* AIPawn = Cast<ACharacter>(MyAIControlelr->GetPawn());
		if (AIPawn == nullptr)
		{
			return EBTNodeResult::Failed;
		}
		FVector AIPawnLocation = AIPawn->GetActorLocation();

		AActor* TargetActor_Player = Cast<AActor>(OwnerComp.GetBlackboardComponent()->GetValueAsObject("TargetActor"));
		if (TargetActor_Player == nullptr)
		{
			return EBTNodeResult::Failed;
		}
		FVector TargetActorLocation_Player = TargetActor_Player->GetActorLocation();

		FRotator MuzzleRotation = UKismetMathLibrary::FindLookAtRotation(AIPawnLocation,TargetActorLocation_Player);

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		AActor* projectileItem = GetWorld()->SpawnActor<AActor>(ProjectileClass,AIPawnLocation,MuzzleRotation,SpawnParams);
		
		AIPawn->SetActorRotation(MuzzleRotation);
		return projectileItem ? EBTNodeResult::Succeeded : EBTNodeResult::Failed;
	}
	return EBTNodeResult::Failed;
}
