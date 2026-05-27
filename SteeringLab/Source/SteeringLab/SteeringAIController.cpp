#include "SteeringAIController.h"
#include "AIAgent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

void ASteeringAIController::BeginPlay()
{
	Super::BeginPlay();
	/*
	if (APawn* PlayerTarget = UGameplayStatics::GetPlayerPawn(this,0))
	{
		BB->SetValueAsObject("PursuitTarget",PlayerTarget);
		if (auto AIAgent = Cast<AAIAgent>(PlayerTarget))
		{
			BB->SetValueAsFloat("DistFromObstacle",AIAgent->GetDistFromObstacle());
		}
		else UE_LOG(LogTemp,Error,TEXT("Failed to cast %s to AIAgent"),*PlayerTarget->GetName());
	}
	*/
}

void ASteeringAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	UE_LOG(LogTemp, Warning, TEXT("[%s] Possessed pawn: %s"), *GetName(), InPawn ? *InPawn->GetName() : TEXT("Null"));
	if (!BehaviorTree)
	{
		UE_LOG(LogTemp, Error, TEXT("[AIController] BT NULL"));
		return;
	}
	if (!BehaviorTree->BlackboardAsset) UE_LOG(LogTemp, Error, TEXT("[%s] BehaviorTree has no BlackboardAsset! Check your BT asset."), *GetName());
	// create and initialize BlackboardComponent
	UBlackboardComponent* BBComp = nullptr;
	bool bGotBB = UseBlackboard(BehaviorTree->BlackboardAsset, BBComp);
	if (bGotBB && InPawn) BBComp->SetValueAsObject("SelfActor", InPawn);
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Blackboard: %s, Pawn: %s"),
			BBComp ? TEXT("Valid") : TEXT("Null"),
			InPawn ? *InPawn->GetName() : TEXT("Null"));
	}
	RunBehaviorTree(BehaviorTree);
	UE_LOG(LogTemp, Warning, TEXT("[%s] Behavior Tree Running"), *GetName());
}


