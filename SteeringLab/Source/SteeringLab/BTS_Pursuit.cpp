#include "BTS_Pursuit.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "DrawDebugHelpers.h"

void UBTS_Pursuit::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	auto Blackboard = OwnerComp.GetBlackboardComponent();
	auto AICharacter = OwnerComp.GetOwner();
	APawn* Target = Cast<APawn>(Blackboard->GetValueAsObject("PursuitTarget"));
	if (!Blackboard || !AICharacter || !Target) return;
	float TickInterval = OwnerComp.GetComponentTickInterval();
	FVector FutureActorLocation = Target->GetActorForwardVector() * 175.f + Target->GetActorLocation();
	if (FVector::DotProduct(Target->GetActorForwardVector(),AICharacter->GetActorForwardVector())<=0.f) FutureActorLocation = Target->GetActorLocation();
	Blackboard->SetValueAsVector("PursuitLocation",FutureActorLocation);
	DrawDebugSphere(
		GetWorld(),
		FutureActorLocation,
		8.f,
		8,
		FColor::Green,
		false,
		1.f,
		0,
		1.f
	);
	
}
