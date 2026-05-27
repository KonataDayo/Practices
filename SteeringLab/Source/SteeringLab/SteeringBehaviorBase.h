#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "SteeringBehaviorBase.generated.h"

UCLASS()
class STEERINGLAB_API USteeringBehaviorBase : public UObject
{
	GENERATED_BODY()

	bool bActivated = false;

public:
	virtual void TurnOn();

	virtual void TurnOff();

	virtual FVector CalculateSteeringForce(AActor* SteeringActor,AActor* Target);

	bool CheckIfActivated() const;
};
