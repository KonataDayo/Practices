#include "SB_Wander.h"
#include "GameFramework/Actor.h"
#include "Kismet/KismetMathLibrary.h"

FVector USB_Wander::CalculateSteeringForce(AActor* SteeringActor, AActor* Target)
{
	if (!Target || !SteeringActor) return Super::CalculateSteeringForce(SteeringActor,Target);
	FVector ForwardVec = 100 * Target->GetActorForwardVector();
	FVector Displacement = UKismetMathLibrary::RandomUnitVector() * 30;
	return ForwardVec + Displacement;
}
