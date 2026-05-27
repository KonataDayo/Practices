#pragma once

#include "CoreMinimal.h"
#include "SteeringBehaviorBase.h"
#include "SB_Wander.generated.h"

UCLASS()
class STEERINGLAB_API USB_Wander : public USteeringBehaviorBase
{
	GENERATED_BODY()
public:
	virtual FVector CalculateSteeringForce(AActor* SteeringActor, AActor* Target) override;
};
