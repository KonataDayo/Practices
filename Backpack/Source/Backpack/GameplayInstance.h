// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"

#include "BackpackCharacter.h"

#include "GameplayInstance.generated.h"

/**
 * Remember to set this GameInstance as default in ProjectSettings->Maps&Mode
 */
UCLASS()
class BACKPACK_API UGameplayInstance : public UGameInstance
{
	GENERATED_BODY()
public:

	//the REAL DataBase
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TArray<FInventoryItem> Inventory;
};
