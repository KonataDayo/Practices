// Fill out your copyright notice in the Description page of Project Settings.


#include "GameplayController.h"
#include "Interactable.h"
#include "GameplayGameMode.h"
#include "GameplayInstance.h"
#include "BackpackCharacter.h"
#include "Engine/World.h"
#include "Engine/Engine.h"


void AGameplayController::AddItemToInventoryByID(FName ID)
{
	AGameplayGameMode* MyGameMode = Cast<AGameplayGameMode>(GetWorld()->GetAuthGameMode());
	if (MyGameMode)
	{
		UDataTable* ItemTable = MyGameMode->GetItemDB();
		FInventoryItem* ItemToAdd = ItemTable->FindRow<FInventoryItem>(ID,"");
		//the real DataBase is stored in the GameplayInstance
		UGameplayInstance* MyGameInstance = Cast<UGameplayInstance>(GetGameInstance());
		if(MyGameInstance && ItemToAdd)
		{
			MyGameInstance->Inventory.Add(*ItemToAdd);
			GEngine->AddOnScreenDebugMessage(-1,5.0f,FColor::Red,TEXT("ADD SUCCEEDED!"));
		}
		else
		{
			if (MyGameInstance)
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("GameInstance EXISTs!"));
			}
			else
			{
				GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("GameInstance Nullptr"));
			}
			GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("ADD FAILED!"));
		}
	}
}

void AGameplayController::CraftItem(FInventoryItem ItemA, FInventoryItem ItemB, AGameplayController* MyController)
{
	//check if we've made a valid craft, or if the items weren't correct and nothing was made
	for (auto Craft : ItemB.CraftCombination)
	{
		if (Craft.ComponentID == ItemA.ItemID)
		{
			UGameplayInstance* MyGameInstance = Cast<UGameplayInstance>(GetGameInstance());
			if (Craft.bDestroyItemA)
			{
				MyGameInstance->Inventory.RemoveSingle(ItemA);
			}
			if (Craft.bDestroyItemB)
			{
				MyGameInstance->Inventory.RemoveSingle(ItemB);
			}
			AddItemToInventoryByID(Craft.ProductID);
			ReloadInventory();
		}
	}
}

void AGameplayController::Interact()
{
	if (CurrentInteractable)
	{
		CurrentInteractable->Interact_Interactable(this);
	}
}

void AGameplayController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindAction("Use", IE_Pressed, this, &AGameplayController::Interact);


}
