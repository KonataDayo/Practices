// Fill out your copyright notice in the Description page of Project Settings.


#include "BlasterHUD.h"

#include "BlasterCharacter.h"
#include "CombatComponent.h"
#include "Weapon.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/Texture2D.h"
#include "UObject/ConstructorHelpers.h"

ABlasterHUD::ABlasterHUD()
{
	/*
	static ConstructorHelpers::FObjectFinder<UTexture2D> CrosshairBottomObj(TEXT("/Game/GAME/Crosshair.Crosshair"));
	if (CrosshairBottomObj.Succeeded())
	{
		CrosshairPackage.CrosshairBottom = CrosshairBottomObj.Object;
		CrosshairPackage.CrosshairTop = CrosshairBottomObj.Object;
	}
	static ConstructorHelpers::FObjectFinder<UTexture2D> CrosshairBottomObject(TEXT("/Game/GAME/Crosshair_horizontal.Crosshair_horizontal"));
	if (CrosshairBottomObject.Succeeded())
	{
		CrosshairPackage.CrosshairLeft = CrosshairBottomObject.Object;
		CrosshairPackage.CrosshairRight = CrosshairBottomObject.Object;
	}
	*/
}

void ABlasterHUD::BeginPlay()
{
	Super::BeginPlay();
	
}

// called by controller and the calculation is done inside the controller file
void ABlasterHUD::DrawHUD()
{
	Super::DrawHUD();
	if (!GEngine || !GEngine->GameViewport) return;
	FVector2D ViewportSize;
	GEngine->GameViewport->GetViewportSize(ViewportSize);
	FVector2D Center(ViewportSize.X/2.f,ViewportSize.Y/2.f);

	float SpreadScaled = CrosshairMaxSpread * CrosshairPackage.CrosshairSpread;
	if (CrosshairPackage.CrosshairBottom)
	{
		FVector2D Spread(0.f,SpreadScaled);
		DrawCrosshair(CrosshairPackage.CrosshairBottom,Center,Spread);
	}
	if (CrosshairPackage.CrosshairLeft)
	{
		FVector2D Spread(0.f, -SpreadScaled);
		DrawCrosshair(CrosshairPackage.CrosshairTop,Center ,Spread);
		
	}
	if (CrosshairPackage.CrosshairRight)
	{
		FVector2D Spread(-SpreadScaled,0.f);
		DrawCrosshair(CrosshairPackage.CrosshairLeft,Center , Spread);
		
	}
	if (CrosshairPackage.CrosshairTop)
	{
		FVector2D Spread(SpreadScaled, 0.f);
		DrawCrosshair(CrosshairPackage.CrosshairRight, Center, Spread);
	}
}

void ABlasterHUD::DrawCrosshair(UTexture2D* Texture, FVector2D ViewportCenter, FVector2D CrosshairSpread)
{
	if (!Texture)
	{
		UE_LOG(LogTemp,Warning,TEXT("crosshair Texture is nullptr"));
		return;
	}
	float CrosshairHeight = Texture->GetSizeY() / 16.f;
	float CrosshairWidth = Texture->GetSizeX() / 16.f;
	DrawTexture(
	Texture,
	ViewportCenter.X - CrosshairWidth * 0.5f  + CrosshairSpread.X,
	ViewportCenter.Y - CrosshairHeight * 0.5f + CrosshairSpread.Y,
	CrosshairWidth,
	CrosshairHeight,
	0.f,
	0.f,
	1.f,
	1.f,
	FLinearColor::Green
	);
}

void ABlasterHUD::SetHUDPackage(const FHUDPackage& package)
{
	CrosshairPackage.CrosshairBottom = package.CrosshairBottom;
	CrosshairPackage.CrosshairLeft = package.CrosshairLeft;
	CrosshairPackage.CrosshairRight = package.CrosshairRight;
	CrosshairPackage.CrosshairTop = package.CrosshairTop;
	CrosshairPackage.CrosshairSpread = package.CrosshairSpread;
}
