#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "FSMAIController.generated.h"

UCLASS()
class FSMWORKSHOP_API AFSMAIController : public AAIController
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category = "FSM")
	TSubclassOf<class UGoalFSM> FSMClass;

	UPROPERTY()
	UGoalFSM* FSM;

	UPROPERTY(VisibleAnywhere, Category = "Sensing")
	class UPawnSensingComponent* PawnSensingComponent;

protected:

	virtual void BeginPlay() override;

	virtual void OnPossess(APawn* InPawn) override;

	UFUNCTION()
	void HandleSeePawn(APawn* PawnParam);

public:

	AFSMAIController();
};
