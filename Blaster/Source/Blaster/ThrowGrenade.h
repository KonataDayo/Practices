// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Projectile.h"
#include "ThrowGrenade.generated.h"

/**
 * 
 */
UCLASS()
class BLASTER_API AThrowGrenade : public AProjectile
{
	GENERATED_BODY()
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* GrenadeMesh;

public:
	AThrowGrenade();
	virtual void BeginPlay() override;
};
