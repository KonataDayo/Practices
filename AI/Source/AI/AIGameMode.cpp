// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#include "AIGameMode.h"
#include "Engine/Engine.h"

AAIGameMode::AAIGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPersonCPP/Blueprints/ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}

void AAIGameMode::StartPlay()
{
	Super::StartPlay();
	// call SpawnBotsTimerElapsed every 2 seconds
	GetWorldTimerManager().SetTimer(TimerHandle_SpawnBots,this,&AAIGameMode::SpawnBotsTimerElapsed,SpawnInterval,true);
	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("StartPlayCalled!"));
}

void AAIGameMode::SpawnBotsTimerElapsed()
{
	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Count Down Finished!!!"));
	UEnvQueryInstanceBlueprintWrapper* QueryInstance = UEnvQueryManager::RunEQSQuery(this,SpawnBotQuery,this,EEnvQueryRunMode::RandomBest5Pct,nullptr);
	if (ensure(QueryInstance))
	{
		//QueryInstance->OnQueryFinishedEvent.AddDynamic(this,&AAIGameMode::OnQueryComplete);
		OnQueryComplete(QueryInstance, EEnvQueryRunMode::Type::RandomBest5Pct);
	}
}

void AAIGameMode::OnQueryComplete(UEnvQueryInstanceBlueprintWrapper* QueryInstance, EEnvQueryRunMode::Type QueryStatus)
{
	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("CountDown Finished Function Called!!!"));
	if (QueryStatus != EEnvQueryStatus::Success)
	{
		UE_LOG(LogTemp,Warning,TEXT("Spawn Bot EQS Query Failed"));
		GEngine->AddOnScreenDebugMessage(-1,3.0f,FColor::Red,TEXT("SpawnBotEQS Query Failed!!!"));
		return;
	}

	TArray<FVector> Locations = QueryInstance->GetResultsAsLocations();
	if (Locations.Num()!=0)
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Location Valid!!!"));
		GetWorld()->SpawnActor<AActor>(MinionClass,Locations[0],FRotator::ZeroRotator); 
		GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Spawn Bot!!!"));
		return;
	}
	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Location Index is NULL"));
}
