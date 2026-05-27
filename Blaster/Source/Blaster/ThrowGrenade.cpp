	// Fill out your copyright notice in the Description page of Project Settings.


#include "ThrowGrenade.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

AThrowGrenade::AThrowGrenade()
{
	GrenadeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GrenadeMesh"));
	RootComponent = GrenadeMesh;
}

void AThrowGrenade::BeginPlay()
{
	Super::BeginPlay();
	UE_LOG(LogTemp, Warning, TEXT("GrenadeMesh Attached: %d"), (GrenadeMesh->GetAttachParent() != nullptr));
	FVector InitiaVelocity = GetActorForwardVector() * 2000.f;
	GrenadeMesh->SetSimulatePhysics(true);
	GrenadeMesh->SetPhysicsLinearVelocity(InitiaVelocity);
}
