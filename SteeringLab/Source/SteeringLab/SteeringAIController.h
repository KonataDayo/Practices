// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "SteeringAIController.generated.h"

/**
 * 
 */
UCLASS()
class STEERINGLAB_API ASteeringAIController : public AAIController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	virtual void OnPossess(APawn* InPawn) override;

private:
	UPROPERTY(EditAnywhere,Category = "AI")
	UBehaviorTree* BehaviorTree;
};
