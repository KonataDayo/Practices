// Fill out your copyright notice in the Description page of Project Settings.


#include "SAIController.h"
#include "Kismet/GameplayStatics.h"
#include "BehaviorTree/BlackboardComponent.h"



void ASAIController::BeginPlay()
{
	Super::BeginPlay();
	RunBehaviorTree(BehaviorTree);

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this,0);
	if (PlayerPawn)
	{
		GetBlackboardComponent()->SetValueAsObject("PlayerCharacter",PlayerPawn);
	}
}
