#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SteeringBehaviorComponent.generated.h"

class USteeringBehaviorBase;

UENUM()
enum class ESteeringType : uint8
{
	EST_Hide		UMETA(DisplayName = "Hide"),
	EST_Wander		UMETA(DisplayName = "Wander"),
	EST_Pursuit		UMETA(DisplayName = "Pursuit")
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class STEERINGLAB_API USteeringBehaviorComponent : public UActorComponent
{
	GENERATED_BODY()

	TMap<ESteeringType,USteeringBehaviorBase*> SteeringBehaviors;

	void InitializeBehaviors();

public:	
	USteeringBehaviorComponent();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void TurnBehaviorOn(ESteeringType BehaviorType);

	void TurnBehaviorOff(ESteeringType BehaviorType);

	FVector Calculate(AActor* SteeringActor,AActor* Target);
};
