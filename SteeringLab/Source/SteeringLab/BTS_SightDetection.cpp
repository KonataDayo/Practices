#include "BTS_SightDetection.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"

void UBTS_SightDetection::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (!Blackboard)
	{
		UE_LOG(LogTemp, Error, TEXT("[BTS SightDetection] Blackboard is NULL!"));
		return;
	}

	AActor* Target = Cast<AActor>(Blackboard->GetValueAsObject(TEXT("PursuitTarget")));
	if (!Target)
	{
		UE_LOG(LogTemp, Verbose, TEXT("[BTS SightDetection] No PursuitTarget"));
		Blackboard->SetValueAsBool(TEXT("bCanBeSeen"), false);
		return;
	}

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController)
	{
		UE_LOG(LogTemp, Error, TEXT("[BTS SightDetection] Owner AIOwner is NULL!"));
		Blackboard->SetValueAsBool(TEXT("bCanBeSeen"), false);
		return;
	}

	bool bSight = AIController->LineOfSightTo(Target);
	UE_LOG(LogTemp, Warning, TEXT("[BTS SightDetection] bCanBeSeen set to %d"), bSight);
	Blackboard->SetValueAsBool(TEXT("bCanBeSeen"), bSight);
}

