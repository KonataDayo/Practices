 // Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileWeapon.h"

#include "DrawDebugHelpers.h"
#include "Projectile.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMeshSocket.h"

void AProjectileWeapon::Fire(const FVector& ImpactPoint)
{
	Super::Fire(ImpactPoint); // equals to AWeapon::Fire
	const USkeletalMeshSocket* MuzzleSocket = GetWeaponMesh()->GetSocketByName("Muzzle");
	if (MuzzleSocket)
	{
		FTransform MuzzleTransform = MuzzleSocket->GetSocketTransform(GetWeaponMesh());
		FVector ToTarget = ImpactPoint - MuzzleTransform.GetLocation();
		FRotator ToTargetRot = ToTarget.Rotation();

		FActorSpawnParameters SpawnParams;
		APawn* instigator = Cast<APawn>(GetOwner());
		if (instigator)
		{
			SpawnParams.Instigator = instigator;
		}
		SpawnParams.Owner = GetOwner();
		UWorld* world = GetWorld();
		if (world)
		{
			world->SpawnActor<AProjectile>(
			Bullet,
			MuzzleTransform.GetLocation(),
			ToTargetRot,
			SpawnParams);
		}
	}
}
