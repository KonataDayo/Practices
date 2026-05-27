// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#include "CamShakeGameMode.h"
#include "CamShakeHUD.h"
#include "CamShakeCharacter.h"
#include "UObject/ConstructorHelpers.h"

ACamShakeGameMode::ACamShakeGameMode()
	: Super()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnClassFinder(TEXT("/Game/FirstPersonCPP/Blueprints/FirstPersonCharacter"));
	DefaultPawnClass = PlayerPawnClassFinder.Class;

	// use our custom HUD class
	HUDClass = ACamShakeHUD::StaticClass();
}
