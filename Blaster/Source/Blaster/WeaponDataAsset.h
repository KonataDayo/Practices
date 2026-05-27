// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "WeaponDataAsset.generated.h"

class UTexture2D;
/**
 * 
 */
UCLASS()
class BLASTER_API UWeaponDataAsset : public UDataAsset
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly,Category="Info")
	UTexture2D* Thumbnail;

	UPROPERTY(EditDefaultsOnly,Category="Info")
	FName WeaponID = FName("ID_NONE");

	UPROPERTY(EditDefaultsOnly,Category="Combat")
	float MaxRecoilPitchVal = 4.0f;
};
