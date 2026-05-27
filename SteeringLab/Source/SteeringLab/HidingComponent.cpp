#include "HidingComponent.h"
#include "Engine/World.h"

UHidingComponent::UHidingComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	
}

void UHidingComponent::GetNearbyObstacles()
{
	AActor* AIAgent = GetOwner();
	if (!AIAgent) return;

	Obstacles.Empty();

	UWorld* World = AIAgent->GetWorld();
	if (!World) return;

	TArray<FOverlapResult> Overlaps;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(AIAgent);

	bool bHit = World->OverlapMultiByChannel(
		Overlaps,
		AIAgent->GetActorLocation(),
		FQuat::Identity,
		ECC_WorldStatic,
		FCollisionShape::MakeSphere(SearchRange),
		Params
	);

	if (!bHit) return;
	for (const FOverlapResult& R : Overlaps)
	{
		AActor* Ob = R.GetActor();
		if (!Ob) continue;
		if (Ob && Ob->ActorHasTag("Obstacle"))
		{
			Obstacles.Add(Ob);
			UE_LOG(LogTemp,Warning,TEXT("ObstacleFound: %s"),*Ob->GetName());
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("ObstacleNumber: %d"), Obstacles.Num());
}

TArray<AActor*> UHidingComponent::GetObstacleArray()
{
	GetNearbyObstacles();
	return Obstacles;
}


// Called when the game starts
void UHidingComponent::BeginPlay()
{
	Super::BeginPlay();

	
}

void UHidingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

float UHidingComponent::GetDistFromObstacle() const
{
	return DistFromObstacle;
}

