#include "GoalFSM.h"
#include "AIController.h"
#include "IdleState.h"
#include "Engine/StaticMesh.h"

void UGoalFSM::ChangeState(EStateType NewState)
{
	if (!OwnerController.IsValid())
	{
		UE_LOG(LogTemp,Error,TEXT("%s: Owner Controller is NULL!"),*GetName());
		return;
	}
	AAIController* AIC = OwnerController.Get();
	CurrentState->Exit(AIC);

	if (!States.Contains(NewState))
	{
		UE_LOG(LogTemp,Error,TEXT("State %d does NOT exist!"),NewState);
		return;
	}
	CurrentState = States[NewState];
	CurrentState->Enter(AIC);
	UE_LOG(LogTemp,Display,TEXT("[%s] Changed to state No.%d successfully"), *GetName(), NewState);
}

void UGoalFSM::Init(AAIController* Controller)
{
	if (!Controller)
	{
		UE_LOG(LogTemp,Error,TEXT("%s: Controller NULL!"), *GetName());
		return;
	}
	OwnerController = TWeakObjectPtr<AAIController>(Controller);

	if (StateDefinitions.Num() == 0)
	{
		UE_LOG(LogTemp,Warning,TEXT("[%s][%s] StateClasses/Definitions are empty"), *OwnerController->GetName(), *GetName());
		return;
	}
	for (TSubclassOf<UStateBase> StateDef : StateDefinitions)
	{
		if (!StateDef) continue;
		if (UStateBase* TempState = NewObject<UStateBase>(this,StateDef))
		{
			EStateType TypeTag = TempState->GetStateType();
			States.Add(TypeTag,TempState);
			TempState->InitAndBinding(this);
			UE_LOG(LogTemp,Display,TEXT("EStateType No.%d: Init and push into dictionary"),TypeTag);
		}
		else UE_LOG(LogTemp,Error,TEXT("%s: Failed to create new state object"), *GetName());
	}

	if (!CurrentState)
	{
		UE_LOG(LogTemp, Display, TEXT("State Initialization: IDLE"));
		CurrentState = States[EStateType::EST_IDLE];
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("State Reinitialization: IDLE"));
		ChangeState(EStateType::EST_IDLE);
	}
	CurrentState->Enter(Controller);
}

TMap<EStateType, UStateBase*> UGoalFSM::GetStates() const
{
	return States;
}

void UGoalFSM::HandleSeePawn(APawn* Pawn)
{
	if (!CurrentState)
	{
		UE_LOG(LogTemp,Error,TEXT("[%s] CurrentState NULL"), *GetName());
		if (States.Contains(EStateType::EST_IDLE))
		{
			CurrentState = States[EStateType::EST_IDLE];
		}
		else
		{
			CurrentState = States[EStateType::EST_NONE];
		}
	}
	CurrentState->HandleEnemySeen(Pawn);
}
