#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "StateBase.generated.h"

UENUM()
enum class EStateType : uint8
{
	EST_NONE		UMETA(DisplayName = "None"),
	EST_IDLE		UMETA(DisplayName = "Idle"),
	EST_ATTACK		UMETA(DisplayName = "Attack"),
	EST_CHASE		UMETA(DisplayName = "Chase"),
	EST_FLEE		UMETA(DisplayName = "Flee")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStateTransitionRequested,EStateType,NewState);

UCLASS(Abstract, Blueprintable)
class FSMWORKSHOP_API UStateBase : public UObject
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "State Logic")
	class UBehaviorTree* LogicBehaviorTree;

	UPROPERTY(EditAnywhere, Category = "State Info")
	EStateType StateType = EStateType::EST_NONE;

public:

	UPROPERTY()
	FOnStateTransitionRequested OnStateTransitionRequested;

	virtual void InitAndBinding(class UGoalFSM* Outer);

	virtual void Enter(class AAIController* OwnerController);

	virtual void Exit(AAIController* OwnerController);

	virtual void HandleEnemySeen(APawn* Enemy);

	virtual void HandleHealthChanged(float NewHealth);

	virtual void HandleAttackCompleted();

	EStateType GetStateType() const;
};
