// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GameplayInstance.h"
#include "GameplayController.generated.h"

/**
 * 
 */
UCLASS()
class BACKPACK_API AGameplayController : public APlayerController
{
	GENERATED_BODY()
public:
	
	UFUNCTION(BlueprintCallable,Category="Utilities")
	void AddItemToInventoryByID(FName ID);

	/*The Interactable that the player is currently looking at
	This will be equal to nullptr if the player is not looking at something that is Interactable*/
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite)
	class AInteractable* CurrentInteractable;

	UFUNCTION(BlueprintCallable,Category="Utilities")
	void CraftItem(FInventoryItem ItemA,FInventoryItem ItemB,AGameplayController* MyController);

	//Reload the player's inventory, call this when you've made changes to the players inventory
	UFUNCTION(BlueprintImplementableEvent,BlueprintCallable,Category="Utilities")
	void ReloadInventory();

protected:
	
	virtual void SetupInputComponent() override;
	
	void Interact();
};
