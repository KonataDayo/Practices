// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Templates/SubclassOf.h"
#include "Perception/PawnSensingComponent.h"
#include "GameFramework/Pawn.h"
#include "SAICharacter.generated.h"

class UPawnSensingComponent;

UCLASS()
class AI_API ASAICharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASAICharacter();

	UPROPERTY(VisibleAnywhere,Category="ProjectileAttributes")
	UProjectileMovementComponent* ProjectileMovementComp;

	UPROPERTY(EditAnywhere,Category="ProjectileAttributes")
	TSubclassOf<AActor> ProjectileClass;

protected:

	UPROPERTY(VisibleAnywhere,Category="AI")
	UPawnSensingComponent* PawnSensingComp;

	UFUNCTION()
	void OnPawnSeen(APawn* Pawn);

	virtual void PostInitializeComponents() override;

	
};
