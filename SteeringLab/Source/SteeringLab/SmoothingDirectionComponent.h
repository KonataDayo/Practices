#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SmoothingDirectionComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class STEERINGLAB_API USmoothingDirectionComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere,Category = "Update Frequency")
	float TickInterval = 0.02f;

	float TimeSinceLastUpdate = 0.f;

	UPROPERTY()
	TArray<FVector> DirectionInLastFiveCheck;

public:	
	USmoothingDirectionComponent();

	void AddDirection(FVector NewDir);

	FVector CalculateSmoothedDir() const;

	void Update(AActor* Actor, float DeltaTime);
protected:
	virtual void BeginPlay() override;
	
};
