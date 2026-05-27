#pragma once

#include "CoreMinimal.h"
#include "SteeringBehaviorBase.h"
#include "SB_Pursuit.generated.h"

UCLASS()
class STEERINGLAB_API USB_Pursuit : public USteeringBehaviorBase
{
	GENERATED_BODY()
public:
	virtual FVector CalculateSteeringForce(AActor* SteeringActor, AActor* Target) override;
};
