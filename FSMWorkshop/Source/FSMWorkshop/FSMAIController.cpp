#include "FSMAIController.h"
#include "GoalFSM.h"
#include "Perception/PawnSensingComponent.h"

AFSMAIController::AFSMAIController()
{
	PawnSensingComponent = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensingComponent"));
}

void AFSMAIController::BeginPlay()
{
	Super::BeginPlay();
	if (!PawnSensingComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("Pawn Sensing Component Failed to Create"));
		return;
	}
}

void AFSMAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	if (!FSM && FSMClass && InPawn)
	{
		FSM = NewObject<UGoalFSM>(this,FSMClass);
		UE_LOG(LogTemp,Display,TEXT("%s: FSM Created"),*InPawn->GetName());
		FSM->Init(this);
	}

	auto States = FSM->GetStates();
	for (TPair<EStateType, UStateBase*>& Pair : States)
	{
		UStateBase* TempState = Pair.Value;
		if (!TempState)
		{
			UE_LOG(LogTemp,Warning,TEXT("[State %d] Failed to get, Corrupted?"), TempState->GetStateType());
			continue;
		}
		PawnSensingComponent->OnSeePawn.AddDynamic(this,&AFSMAIController::HandleSeePawn);
	}

}

void AFSMAIController::HandleSeePawn(APawn* PawnParam)
{
	if (!FSM) return;
	FSM->HandleSeePawn(PawnParam);
}
