#include "BTS_Hide.h"
#include "AIAgent.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "HidingComponent.h"
#include "DrawDebugHelpers.h"

void UBTS_Hide::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	auto AIController = OwnerComp.GetAIOwner();
	if (!Blackboard || !AIController)
	{
		UE_LOG(LogTemp, Error, TEXT("[BTS_Hide]Failed to cast to Agent"));
		UE_LOG(LogTemp, Log, TEXT("OwnerComp.GetAIOwner() class = %s"), *OwnerComp.GetAIOwner()->GetPawn()->GetClass()->GetName());
		return;
	}

	APawn* AgentPawn = AIController->GetPawn();
	AAIAgent* Agent = Cast<AAIAgent>(AgentPawn);
	if (!Agent)
	{
		UE_LOG(LogTemp, Error, TEXT("[BTS_Hide] Agent cast failed"));
		return;
	}

	bool bSight = Blackboard->GetValueAsBool("bCanBeSeen");
	if (!bSight)
	{
		UE_LOG(LogTemp,Warning,TEXT("Target is OUT of Sight"));
		return;
	}

	TArray<AActor*> ObstacleArray = Agent->GetNearbyObstacles();
	FVector BestHidingSpot = FVector::ZeroVector;
	APawn* Target = Cast<APawn>(Blackboard->GetValueAsObject("PursuitTarget"));
	if (!Target || ObstacleArray.Num() == 0) return;

	for (AActor* Ob : ObstacleArray)
	{
		if (!Ob) continue;
		FVector BoxExtend = Ob->GetComponentsBoundingBox().GetExtent();
		float ObRadius = FMath::Max3(BoxExtend.X,BoxExtend.Y,BoxExtend.Z);
		float Dist = FVector::Dist(Ob->GetActorLocation(),Agent->GetActorLocation());
		FVector Dir = (Ob->GetActorLocation() - Target->GetActorLocation()).GetSafeNormal();
		float Offset = ObRadius + Agent->GetDistFromObstacle() + 50.f;
		FVector HidingSpot = Offset * Dir + Ob->GetActorLocation();
		if (BestHidingSpot.Size() == 0.f) BestHidingSpot = HidingSpot;
		else BestHidingSpot = FVector::Dist(BestHidingSpot,Agent->GetActorLocation()) < FVector::Dist(Agent->GetActorLocation(),HidingSpot)
			? BestHidingSpot : HidingSpot;
	}
	if (BestHidingSpot.IsNearlyZero())
	{
		UE_LOG(LogTemp,Warning,TEXT("[BTS_Hide]Should Evade"));
		Blackboard->SetValueAsVector("HideLocation",Agent->GetActorLocation());
		return;
	}
	Blackboard->SetValueAsVector("HideLocation",BestHidingSpot);
	DrawDebugSphere(
		GetWorld(),
		BestHidingSpot,
		100.f,
		8,
		FColor::Red,
		false,
		2.f,
		0,
		1.f
	);
}
