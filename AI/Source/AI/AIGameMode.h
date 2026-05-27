// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AICharacter.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/Actor.h"
#include "EnvironmentQuery/EnvQueryManager.h"
#include "EnvironmentQuery/EnvQueryTypes.h"
#include "EnvironmentQuery/EnvQueryInstanceBlueprintWrapper.h"
#include "TimerManager.h"
#include "AIGameMode.generated.h"

class UEnvQuery;


UCLASS(minimalapi)
class AAIGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAIGameMode();

	virtual void StartPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "EQS")
	FTimerHandle TimerHandle_SpawnBots;

	UFUNCTION()
	void SpawnBotsTimerElapsed();

	UPROPERTY(EditAnywhere, Category = "EQS")
	float SpawnInterval = 2.0f;

	UPROPERTY(EditAnywhere,Category="EQS")
	UEnvQuery* SpawnBotQuery;

	UFUNCTION()
	void OnQueryComplete(UEnvQueryInstanceBlueprintWrapper* QueryInstance,EEnvQueryRunMode::Type QueryStatus);

	UPROPERTY(EditAnywhere,Category="EQS")
	TSubclassOf<AActor> MinionClass;
};



