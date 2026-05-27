// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.generated.h"

UCLASS()
class BACKPACK_API AInteractable : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AInteractable();

	/*
	*The function that is called when the player interact with the Interactable
	*Designers may implement whatever custom functionality they want in the blueprint
	*Implementations are in BLUEPRINT rather than cpp
	*/
	UFUNCTION(BlueprintImplementableEvent)
		void Interact_Interactable(APlayerController* Controller);

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	UPROPERTY(EditDefaultsOnly)
	FString Name;

	UPROPERTY(EditDefaultsOnly)
	FString Action;

	//Implementation is right here as well
	UFUNCTION(BlueprintCallable,Category="Pickup")
	FString GetUseText() const {return FString::Printf(TEXT("%s : Press E to %s"), *Name, *Action);}

};
