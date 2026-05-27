#include "AIAgent.h"
#include "Perception/AIPerceptionComponent.h"

AAIAgent::AAIAgent()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AAIAgent::BeginPlay()
{
	Super::BeginPlay();
}

void AAIAgent::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AAIAgent::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

