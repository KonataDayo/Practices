#include "SteeringBehaviorComponent.h" 
#include "SB_Pursuit.h"
#include "SB_Wander.h"
#include "SteeringBehaviorBase.h"

void USteeringBehaviorComponent::InitializeBehaviors()
{
	SteeringBehaviors.FindOrAdd(ESteeringType::EST_Wander);
	SteeringBehaviors[ESteeringType::EST_Wander] = NewObject<USB_Wander>(this);
	SteeringBehaviors.FindOrAdd(ESteeringType::EST_Pursuit);
	SteeringBehaviors[ESteeringType::EST_Pursuit] = NewObject<USB_Pursuit>(this);
}

USteeringBehaviorComponent::USteeringBehaviorComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void USteeringBehaviorComponent::BeginPlay()
{
	Super::BeginPlay();
	InitializeBehaviors();
	//TurnBehaviorOn(ESteeringType::EST_Wander);
}

void USteeringBehaviorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void USteeringBehaviorComponent::TurnBehaviorOn(ESteeringType BehaviorType)
{
	USteeringBehaviorBase** Behavior = SteeringBehaviors.Find(BehaviorType);
	if (!Behavior)
	{
		UE_LOG(LogTemp,Error,TEXT("[SteeringBehaviorComponent] Failed to Find in Map"));
		return;
	}
	if (!*Behavior)
	{
		UE_LOG(LogTemp, Error, TEXT("[SteeringBehaviorComponent] Failed to Init Steering Behavior"));
		return;
	}
	(*Behavior)->TurnOn();
}

void USteeringBehaviorComponent::TurnBehaviorOff(ESteeringType BehaviorType)
{
	USteeringBehaviorBase** Behavior = SteeringBehaviors.Find(BehaviorType);
	if (!Behavior)
	{
		UE_LOG(LogTemp, Error, TEXT("[SteeringBehaviorComponent] Failed to Find in Map"));
		return;
	}
	if (!*Behavior)
	{
		UE_LOG(LogTemp, Error, TEXT("[SteeringBehaviorComponent] Failed to init"));
		return;
	}
	(*Behavior)->TurnOff();
}

FVector USteeringBehaviorComponent::Calculate(AActor* SteeringActor,AActor* Target)
{
	FVector TotalSteeringForce = FVector::ZeroVector;
	if (Target)
	{
		for (TPair<ESteeringType,USteeringBehaviorBase*>& Pair : SteeringBehaviors)
		{
			USteeringBehaviorBase* Behavior = Pair.Value;
			if (!Behavior) continue;
			if (Behavior->CheckIfActivated())
			{
				FVector BehaviorForce = Behavior->CalculateSteeringForce(SteeringActor,Target);
				TotalSteeringForce += BehaviorForce;
				UE_LOG(LogTemp,Display,TEXT("[%s]Contributed %f,%f,%f"),*Behavior->GetName(),BehaviorForce.X, BehaviorForce.Y, BehaviorForce.Z);
			}
		}
	}
	return TotalSteeringForce;
}
