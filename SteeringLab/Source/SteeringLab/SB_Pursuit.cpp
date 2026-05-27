#include "SB_Pursuit.h"
#include "GameFramework/Actor.h"
#include "GameFramework/MovementComponent.h"

FVector USB_Pursuit::CalculateSteeringForce(AActor* SteeringActor,AActor* Target)
{
 	if (!Target || !SteeringActor) return Super::CalculateSteeringForce(SteeringActor, Target);
	float PredictTime = -1.f;
	float CurrentSpeed = SteeringActor->GetVelocity().Size();
	if (UActorComponent* Comp = Target->FindComponentByClass(UMovementComponent::StaticClass()))
	{
		if (UMovementComponent* MoveComp = Cast<UMovementComponent>(Comp))
		{
			PredictTime = CurrentSpeed / MoveComp->GetMaxSpeed();
		}
	}
	if (PredictTime < 0.f) PredictTime = CurrentSpeed / 600.f;
	FVector TargetPos = Target->GetActorLocation();
	FVector OurPos = SteeringActor->GetActorLocation();
	FVector PursuitPos = Target->GetActorForwardVector() * PredictTime + TargetPos;
	FVector ToTarget = OurPos - TargetPos;
	float Dist = ToTarget.Size();
	ToTarget = (ToTarget / Dist) * 3.f;
	return ToTarget;
}
