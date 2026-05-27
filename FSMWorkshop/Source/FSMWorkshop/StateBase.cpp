#include "StateBase.h"
#include "AIController.h"
#include "GoalFSM.h"
#include "BehaviorTree/BehaviorTree.h"

void UStateBase::InitAndBinding(UGoalFSM* Outer)
{
	if (!Outer)
	{
		UE_LOG(LogTemp,Error,TEXT("%s: outer FSM is NULL!!"),*GetName());
		return;
	}
	OnStateTransitionRequested.AddDynamic(Outer,&UGoalFSM::UGoalFSM::ChangeState);
}

void UStateBase::Enter(AAIController* OwnerController)
{
	UE_LOG(LogTemp,Display,TEXT("-----%s: State Entry-----"),*GetName());
	if (!OwnerController)
	{
		UE_LOG(LogTemp,Error,TEXT("%s: OwnerController Parameter is NULL!"), *GetName())
		return;
	}

	if (!LogicBehaviorTree)
	{
		UE_LOG(LogTemp,Error,TEXT("%s: Logic Behavior Tree MISS! Check Your BP"),*GetName());
		return;
	}

	OwnerController->RunBehaviorTree(LogicBehaviorTree);
	UE_LOG(LogTemp,Display,TEXT("Run BT %s"), *LogicBehaviorTree->GetName());
}

void UStateBase::Exit(AAIController* OwnerController)
{
	UE_LOG(LogTemp, Display, TEXT("-----%s: State Exit-----"), *GetName());
	if (!OwnerController)
	{
		UE_LOG(LogTemp, Error, TEXT("%s: OwnerController Parameter is NULL!"), *GetName());
		return;
	}

	UBehaviorTreeComponent* BTComp = OwnerController->FindComponentByClass<UBehaviorTreeComponent>();
	if (!BTComp)
	{
		UE_LOG(LogTemp, Error, TEXT("%s: OwnerController does NOT have a BehaviorTreeComponent"), *GetName());
		return;
	}
	BTComp->StopTree(EBTStopMode::Forced);
}

void UStateBase::HandleEnemySeen(APawn* Enemy){}
void UStateBase::HandleHealthChanged(float NewHealth){}
void UStateBase::HandleAttackCompleted(){}

EStateType UStateBase::GetStateType() const
{
	return StateType;
}
