// Fill out your copyright notice in the Description page of Project Settings.


#include "Pickup.h"

APickup::APickup()
{
	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
	if (PickupMesh)
	{
		PickupMesh->SetSimulatePhysics(true);
	}
	ItemID = FName("Please enter an ID");
}
