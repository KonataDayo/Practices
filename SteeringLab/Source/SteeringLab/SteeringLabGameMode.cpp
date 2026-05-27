// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#include "SteeringLabGameMode.h"
#include "SteeringLabCharacter.h"
#include "UObject/ConstructorHelpers.h"

ASteeringLabGameMode::ASteeringLabGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPersonCPP/Blueprints/ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
