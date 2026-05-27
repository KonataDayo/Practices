#include "IdleState.h"

void UIdleState::HandleEnemySeen(APawn* Enemy)
{
	Super::HandleEnemySeen(Enemy);
	if (!Enemy)
	{
		UE_LOG(LogTemp,Warning,TEXT("%S: Enemy NULL"),*GetName());
	}
	OnStateTransitionRequested.Broadcast(EStateType::EST_ATTACK);
}
