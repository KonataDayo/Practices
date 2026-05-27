#include "BTT_Pursuit.h"
#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UBTT_Pursuit::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	auto Blackboard = OwnerComp.GetBlackboardComponent();
	auto AIOwner = OwnerComp.GetAIOwner();
	if (!Blackboard || !AIOwner) return EBTNodeResult::Failed;
	APawn* Target = Cast<APawn>(Blackboard->GetValueAsObject("PursuitTarget"));
	float TickInterval = OwnerComp.GetComponentTickInterval();
	FVector FutureActorLocation = Target->GetActorForwardVector() * TickInterval + Target->GetActorLocation();

	return EBTNodeResult::Succeeded;
}
