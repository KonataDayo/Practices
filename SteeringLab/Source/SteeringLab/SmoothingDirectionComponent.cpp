#include "SmoothingDirectionComponent.h"
#include "GameFramework/Actor.h"

USmoothingDirectionComponent::USmoothingDirectionComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void USmoothingDirectionComponent::AddDirection(FVector NewDir)
{
	if (DirectionInLastFiveCheck.Num() >= 5) DirectionInLastFiveCheck.RemoveAt(0);
	DirectionInLastFiveCheck.Add(NewDir);
}

FVector USmoothingDirectionComponent::CalculateSmoothedDir() const
{
	FVector SmoothedDir;
	for (FVector dir : DirectionInLastFiveCheck)
	{
		SmoothedDir += dir;
	}
	return SmoothedDir / DirectionInLastFiveCheck.Num();
}

void USmoothingDirectionComponent::Update(AActor* Actor,float DeltaTime)
{
	TimeSinceLastUpdate += DeltaTime;
	if (TimeSinceLastUpdate < TickInterval) return;
	TimeSinceLastUpdate = 0.f;

	FVector Dir = Actor->GetVelocity().GetSafeNormal();
	AddDirection(Dir);
}

void USmoothingDirectionComponent::BeginPlay()
{
	Super::BeginPlay();


}


