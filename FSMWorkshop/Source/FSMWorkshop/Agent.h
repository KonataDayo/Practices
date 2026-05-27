#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Agent.generated.h"

UCLASS()
class FSMWORKSHOP_API AAgent : public APawn
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere)
	class UCapsuleComponent* Capsule;

public:
	AAgent();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
