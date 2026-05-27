// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTT_AddSteeringForce.generated.h"

class ACharacter;

UCLASS()
class STEERINGLAB_API UBTT_AddSteeringForce : public UBTTaskNode
{
	GENERATED_BODY()

	FVector Separation(const TArray<ACharacter*>& Neighbors, AActor* Self);

public:
	explicit UBTT_AddSteeringForce(const FObjectInitializer& ObjectInitializer);
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
};
