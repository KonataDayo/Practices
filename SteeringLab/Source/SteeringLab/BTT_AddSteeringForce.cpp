#include "BTT_AddSteeringForce.h"
#include "AIAgent.h"
#include "BehaviorTree/BlackboardComponent.h"

FVector UBTT_AddSteeringForce::Separation(const TArray<ACharacter*>& Neighbors, AActor* Self)
{
	// Self is an AI Agent!!
	FVector SteeringForce = FVector::ZeroVector;
	if (Neighbors.Num() == 0) return SteeringForce;
	float MaxForce = 100.f;
	for (auto& nbr : Neighbors)
	{
		if (!nbr) continue;
		// start separating at this Radius
		constexpr float desiredRadius = 500.f;
		FVector ToAgent = Self->GetActorLocation() - nbr->GetActorLocation();

		// filter
		float Dist = ToAgent.Size();
		if (Dist <= KINDA_SMALL_NUMBER) continue;

		float Scale = FMath::Pow((desiredRadius - Dist) / desiredRadius,2); // [0,1]
		//float Scale = (desiredRadius - Dist) / desiredRadius; // [0,1]

		if (Scale <= 0.f) continue;
		SteeringForce += ToAgent.GetSafeNormal() * Scale;
	}
	if (SteeringForce.Size() > MaxForce) SteeringForce = SteeringForce.GetSafeNormal() * MaxForce;
	return SteeringForce;
}

UBTT_AddSteeringForce::UBTT_AddSteeringForce(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	bNotifyTick = true;
	NodeName = TEXT("AddSteeringForce");
}

void UBTT_AddSteeringForce::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickTask(OwnerComp, NodeMemory, DeltaSeconds);
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	if (!BB) return;
	auto Self = Cast<AAIAgent>(BB->GetValueAsObject("SelfActor"));
	if (!Self)
	{
		UE_LOG(LogTemp, Warning, TEXT("[AddSteeringForce] Failed to cast to AIAgent"));
		return;
	}
	TArray<ACharacter*> Neighbors = Self->GetNeighbors();
	// Separation
	FVector SteeringForce = Separation(Neighbors,Self);
	Self->AddSteeringForce(SteeringForce,DeltaSeconds);
}

EBTNodeResult::Type UBTT_AddSteeringForce::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	return EBTNodeResult::InProgress;
}
