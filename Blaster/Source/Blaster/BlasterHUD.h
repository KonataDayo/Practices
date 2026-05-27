// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BlasterHUD.generated.h"

/**
 * 
 */

USTRUCT(BlueprintType)
struct FHUDPackage
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	UTexture2D* CrosshairTop;

	UPROPERTY(EditAnywhere)
	UTexture2D* CrosshairBottom;

	UPROPERTY(EditAnywhere)
	UTexture2D* CrosshairLeft;

	UPROPERTY(EditAnywhere)
	UTexture2D* CrosshairRight;

	UPROPERTY(VisibleAnywhere)
	float CrosshairSpread;
};

UCLASS()
class BLASTER_API ABlasterHUD : public AHUD
{
	GENERATED_BODY()

public:

	ABlasterHUD();

	virtual void BeginPlay() override;

	virtual void DrawHUD() override;

	void DrawCrosshair(UTexture2D* Texture, FVector2D ViewportCenter, FVector2D CrosshairSpread);

	void SetHUDPackage(const FHUDPackage& package);

private:
	FHUDPackage CrosshairPackage;

	UPROPERTY(VisibleAnywhere)
	FVector2D SpreadFactor;

	UPROPERTY(EditAnywhere)
	float CrosshairMaxSpread = 16.f;
};
