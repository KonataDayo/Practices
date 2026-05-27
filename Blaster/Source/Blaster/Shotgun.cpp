// Fill out your copyright notice in the Description page of Project Settings.


#include "Shotgun.h"

#include "BlasterCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMeshSocket.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "DrawDebugHelpers.h"
#include "Components/CapsuleComponent.h"

void AShotgun::Fire(const FVector& ImpactPoint)
{
	AWeapon::Fire(ImpactPoint);
	const USkeletalMeshSocket* MuzzleSocket = GetWeaponMesh()->GetSocketByName("b_gun_muzzleflashSocket");
	if (!MuzzleSocket)
	{
		UE_LOG(LogTemp,Warning,TEXT("Cannot find Muzzle socket"));
		return;
	}
	FTransform MuzzleTransform = MuzzleSocket->GetSocketTransform(GetWeaponMesh());
	FVector MuzzleLocation = MuzzleTransform.GetLocation();
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(UGameplayStatics::GetPlayerPawn(this,0));
	for (uint32 i = 0;i<BulletNumber;i++)
	{
		// line trace
		FHitResult HitResult;
		FVector ToTarget = (ImpactPoint - MuzzleLocation).GetSafeNormal();
		FVector RandomSpread = UKismetMathLibrary::RandomUnitVector() * BulletSpreadFactor;
		


		FVector End = ToTarget*5000.f + MuzzleLocation + UKismetMathLibrary::RandomUnitVector() * BulletSpreadFactor;
		GetWorld()->LineTraceSingleByChannel(HitResult,MuzzleLocation,End,ECollisionChannel::ECC_Visibility,Params);
		FColor HitColor;
		if (HitResult.bBlockingHit)
		{
			HitColor = FColor::Red;
			AActor* HitActor = HitResult.GetActor();
			if (HitActor)
			{
				ABlasterCharacter* Character = Cast<ABlasterCharacter>(HitActor);
				UE_LOG(LogTemp, Warning, TEXT("HIT ACTOR"))
				if (Character)
				{
					HitColor = FColor::Orange;
					if (Character->GetCapsuleComponent()->IsOverlappingComponent(HitResult.GetComponent()) || Character->GetMesh()->IsOverlappingComponent(HitResult.GetComponent()))
					{
						UE_LOG(LogTemp,Warning,TEXT("Capsule Component Hit"));
						HitColor = FColor::Purple;
					}
					else UE_LOG(LogTemp, Warning, TEXT("DIDN'T Capsule Component Hit"));
				}
			}
			else UE_LOG(LogTemp,Warning,TEXT("didn't hit actor"))
		}
		else HitColor = FColor::Green;
		DrawDebugLine(GetWorld(),MuzzleLocation,End,HitColor,false,15.f,0,1.0f);

	}

}
