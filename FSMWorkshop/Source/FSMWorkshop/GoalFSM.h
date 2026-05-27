#pragma once

#include "CoreMinimal.h"
#include "StateBase.h"
#include "UObject/NoExportTypes.h"
#include "GoalFSM.generated.h"

UCLASS(Blueprintable)
class FSMWORKSHOP_API UGoalFSM : public UObject
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<EStateType, UStateBase*> States;

	UPROPERTY()
	UStateBase* CurrentState;

	UPROPERTY(EditAnywhere, Category = "FSM State")
	TArray<TSubclassOf<UStateBase>> StateDefinitions;

	UPROPERTY()
	TWeakObjectPtr<class AAIController> OwnerController;

public:
	UFUNCTION(BlueprintCallable)
	void ChangeState(EStateType NewState);

	void Init(AAIController* Controller);

	TMap<EStateType, UStateBase*> GetStates() const;

public:
	void HandleSeePawn(APawn* Pawn);	
};
