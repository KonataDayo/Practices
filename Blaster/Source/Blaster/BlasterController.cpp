// Fill out your copyright notice in the Description page of Project Settings.


#include "BlasterController.h"

#include "BlasterHUD.h"
#include "GameFramework/HUD.h"

void ABlasterController::BeginPlay()
{
	Super::BeginPlay();
	ABlasterHUD* CurrentHUD = Cast<ABlasterHUD>(GetHUD());
	if (CurrentHUD)
	{
		UE_LOG(LogTemp,Warning,TEXT("Player Controller Draw HUD"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Player Controller HAS NO HUD"));
	}
}
