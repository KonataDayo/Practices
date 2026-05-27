#pragma once

#include "CoreMinimal.h"
#include "StateBase.h"
#include "IdleState.generated.h"

UCLASS()
class FSMWORKSHOP_API UIdleState : public UStateBase
{
	GENERATED_BODY()

protected:

	virtual void HandleEnemySeen(APawn* Enemy) override;

};
