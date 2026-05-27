// Fill out your copyright notice in the Description page of Project Settings.


#include "HitscanWeapon.h"

#include "BlasterCharacter.h"
#include "Camera/CameraComponent.h"
#include "DrawDebugHelpers.h"
#include "Engine.h"
#include "Slate/SceneViewport.h"
#include "Engine/World.h"

void AHitscanWeapon::Fire(const FVector& ImpactPoint)
{
	Super::Fire(ImpactPoint);
	if (Player == nullptr) return;
	FTransform CameraTransfrom = Player->GetFollowCamera()->GetComponentTransform();
	FVector2D ViewportSize;
	if (GEngine && GEngine->GameViewport)
	{
		ViewportSize = GEngine->GameViewport->GetGameViewport()->GetSize();
	}
	FHitResult HitResult;
	FVector2D CrosshairLocation = FVector2D(ViewportSize.X / 2.f, ViewportSize.Y / 2.f);
	FVector WorldLocation;
	FVector WorldDirection;
	bool bToWorld = UGameplayStatics::DeprojectScreenToWorld(
	UGameplayStatics::GetPlayerController(this,0),
	CrosshairLocation,
	WorldLocation,
	WorldDirection
	);
	if (UWorld* world = GetWorld())
	{
		FVector Start = CameraTransfrom.GetLocation() + CameraTransfrom.GetRotation().GetForwardVector() * 60.f;
		FVector End = WorldLocation + WorldDirection*3000.f;
		FCollisionQueryParams CollisionQueryParams;
		CollisionQueryParams.AddIgnoredActor(Player);
		CollisionQueryParams.AddIgnoredActor(this);
		world->LineTraceSingleByChannel(HitResult,Start,End,ECollisionChannel::ECC_Visibility,CollisionQueryParams);
		if (HitResult.bBlockingHit)
		{
			GEngine->AddOnScreenDebugMessage(-1,3.0f,FColor::Cyan,TEXT("Hitscan Hit"));
			if (AActor* HitActor = Cast<AActor>(HitResult.GetActor()))
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green,
					FString::Printf(TEXT("Overlapped with: %s"), *HitActor->GetName()));
			}
		}
		
	}
	
}
