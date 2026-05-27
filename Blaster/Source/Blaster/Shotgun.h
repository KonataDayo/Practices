// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HitscanWeapon.h"
#include "Shotgun.generated.h"

/**
 * 
 */
UCLASS()
class BLASTER_API AShotgun : public AHitscanWeapon
{
	GENERATED_BODY()
protected:
	virtual void Fire(const FVector& ImpactPoint) override;

private:
	UPROPERTY(EditAnywhere ,Category="Shotgun Attributes")
	uint32 BulletNumber = 10;

	UPROPERTY(EditAnywhere ,Category="Shotgun Attributes")
	float SphereToMuzzleDistance;

	UPROPERTY(EditAnywhere, Category="Shotgun Attributes")
	float BulletSpreadFactor = 50.f;
};
