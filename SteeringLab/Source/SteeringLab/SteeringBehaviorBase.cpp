#include "SteeringBehaviorBase.h"

void USteeringBehaviorBase::TurnOn()
{
	if (bActivated) return;
	bActivated = true;
}

void USteeringBehaviorBase::TurnOff()
{
	if (!bActivated) return;
	bActivated = false;
}

FVector USteeringBehaviorBase::CalculateSteeringForce(AActor* SteeringActor,AActor* Target)
{
	UE_LOG(LogTemp,Warning,TEXT("Accidentally Call BaseClass Calculation Function"));
	return FVector::ZeroVector;
}

bool USteeringBehaviorBase::CheckIfActivated() const
{
	return bActivated;
}
