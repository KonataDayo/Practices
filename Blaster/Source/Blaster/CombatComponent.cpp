// Fill out your copyright notice in the Description page of Project Settings.


#include "CombatComponent.h"
#include "BlasterCharacter.h"
#include "BlasterController.h"
#include "Weapon.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/Engine.h"
#include "Engine/SkeletalMeshSocket.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "ProjectileWeapon.h"
#include "TimerManager.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PawnMovementComponent.h"
#include "Projectile.h"

// Sets default values for this component's properties
UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	
}


// Called when the game starts
void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();
	if (!Player)
	{
		Player = Cast<ABlasterCharacter>(GetOwner());
	}

}

void UCombatComponent::EquipWeapon(AWeapon* WeaponToEquip)
{
	if (Player == nullptr || WeaponToEquip == nullptr) return;
	if (EquippedWeapon == nullptr)
	{
		EquippedWeapon = WeaponToEquip;
		EquippedWeapon->SetWeaponState(EWeaponState::EWS_Equipped);
		EquippedWeapon->AttachToComponent(Player->GetMesh(),FAttachmentTransformRules::KeepRelativeTransform,FName("RightHandSocket"));
		EquippedWeapon->SetOwner(Player);
		EquippedWeapon->GetWeaponMesh()->SetRelativeLocation(FVector(0.f,0.f,0.f));
		EquippedWeapon->GetWeaponMesh()->SetRelativeRotation(FRotator(0.0f,110.0f,00.0f));
		EquippedWeapon->WeaponWidget->SetVisibility(false);
		Player->SetEquipped(true);
		EquippedWeapon->Player = Player;
	}
	WeaponInventory.Add(WeaponToEquip);
	
}

void UCombatComponent::AddToCurrentWeaponIndex(int amount)
{
	CurrentWeaponIndex = FMath::Clamp<uint32>(CurrentWeaponIndex + amount ,0 ,WeaponInventory.Num()-1);
}

void UCombatComponent::SwitchWeapon()
{
	if (bCanSwitchWeapon == false) return;
	EquippedWeapon->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	EquippedWeapon->SetWeaponState(EWeaponState::EWS_EquippedSecondary);
	// attach previous weapon to back
	if (Player == nullptr) return;
	const USkeletalMeshSocket* backsocket = Player->GetMesh()->GetSocketByName("backSocket");
	if (backsocket)
	{
		backsocket->AttachActor(EquippedWeapon,Player->GetMesh());
	}
	// new weapon
	EquippedWeapon = WeaponInventory[CurrentWeaponIndex];
	EquippedWeapon->SetWeaponState(EWeaponState::EWS_Equipped);
	EquippedWeapon->AttachToComponent(Player->GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, FName("RightHandSocket"));
	EquippedWeapon->SetOwner(Player);
	EquippedWeapon->GetWeaponMesh()->SetRelativeLocation(FVector(0.f, 0.f, 0.f));
	EquippedWeapon->GetWeaponMesh()->SetRelativeRotation(FRotator(0.0f, 110.0f, 00.0f));
	EquippedWeapon->WeaponWidget->SetVisibility(false);
	Player->SetEquipped(true);
	EquippedWeapon->Player = Player;
	// start timer
	bCanSwitchWeapon = false;
	Player->GetWorldTimerManager().SetTimer(SwitchTimer,this,&UCombatComponent::OnSwitchTimerUp,SwitchInterval);
}

void UCombatComponent::OnSwitchTimerUp()
{
	bCanSwitchWeapon = true;
}

void UCombatComponent::ThrowGrenade()
{
	if (!Player) return;
	FVector ForwordVec = Player->GetGrenadeLocation().ForwardVector;
	FVector StartLocation = Player->GetGrenadeLocation() + ForwordVec*100.f;
	FVector ToTarget = HitTarget - StartLocation;
	UWorld* world = GetWorld();
	if (world)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = Player;
		SpawnParams.Instigator = Player;
		world->SpawnActor<AProjectile>(Player->ThrowGrenadeClass,StartLocation,ToTarget.Rotation(),SpawnParams);
		UE_LOG(LogTemp,Warning,TEXT("Toss Grenade"));
	}
	Player->GrenadeMeshComp->SetVisibility(false);
}

void UCombatComponent::TraceUnderCrosshairs(FHitResult& HitResult)
{
	FVector2D viewportSize;
	if (GEngine && GEngine->GameViewport)
	{
		GEngine->GameViewport->GetViewportSize(viewportSize);
	}
	FVector2D CrosshairsPosition(viewportSize.X/2.f,viewportSize.Y/2.f);
	FVector WorldPosition;
	FVector WorldDirection;
	bool bViewToWorld = UGameplayStatics::DeprojectScreenToWorld(
		UGameplayStatics::GetPlayerController(this,0),
		CrosshairsPosition,	
		WorldPosition,
		WorldDirection);
	if (bViewToWorld)
	{
		FVector EndTrace = WorldPosition + WorldDirection * TRACE_LENGTH;
		FCollisionQueryParams CollisionParams;
		CollisionParams.AddIgnoredActor(UGameplayStatics::GetPlayerController(this, 0));
		bool bTrace = GetWorld()->LineTraceSingleByChannel(HitResult,WorldPosition,EndTrace,
			ECC_Visibility,CollisionParams);
		if (bTrace)
		{
			if (!HitResult.bBlockingHit)
			{
				HitResult.ImpactPoint = EndTrace;
			}
			else
			{
				//DrawDebugSphere(GetWorld(),HitResult.ImpactPoint,10.0f,10,FColor::Red);
			}
			HitTarget = HitResult.ImpactPoint;
		}
		if(EquippedWeapon)
		{
			auto muzzle = EquippedWeapon->GetWeaponMesh()->GetSocketByName("Muzzle");
			if (muzzle)
			{
				DrawDebugLine(GetWorld(),muzzle->GetSocketLocation(EquippedWeapon->GetWeaponMesh()), HitResult.ImpactPoint, FColor::Red, false, -1, 0, 1.5f);
				DrawDebugLine(GetWorld(), muzzle->GetSocketLocation(EquippedWeapon->GetWeaponMesh()),
					muzzle->GetSocketLocation(EquippedWeapon->GetWeaponMesh())+muzzle->GetSocketTransform(EquippedWeapon->GetWeaponMesh()).GetRotation().GetForwardVector() * 2000.f,
					FColor::Yellow, false, -1, 0, 1.5f);
				//auto handsocket = Player->GetMesh()->GetBoneLocation("hand_r",EBoneSpaces::WorldSpace);
				//HandRot = UKismetMathLibrary::FindLookAtRotation(handsocket,muzzle->GetSocketLocation(EquippedWeapon->GetWeaponMesh()) + muzzle->GetSocketTransform(EquippedWeapon->GetWeaponMesh()).GetRotation().GetForwardVector() * 2000.f);
			}
			FTransform CameraTransfrom = Player->GetFollowCamera()->GetComponentTransform();
			DrawDebugLine(GetWorld(), CameraTransfrom.GetLocation() + CameraTransfrom.GetRotation().GetForwardVector() * 60.f,EndTrace,FColor::Orange,false,-1, 0, 0.6f);
		}
	}

}
// Called every frame
void UCombatComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	FHitResult HitResult;
	TraceUnderCrosshairs(HitResult);
	// update every frame since it needs to spread
	SetHUDCrosshairs(DeltaTime);
}

void UCombatComponent::StartFireTimer()
{
	if (Player==nullptr || EquippedWeapon==nullptr) return;
	Player->GetWorldTimerManager().SetTimer(FireTimer,this,&UCombatComponent::FireTimerFinished,EquippedWeapon->FireInterval);
	bCanFire = false;
}

void UCombatComponent::FireTimerFinished()
{
	bCanFire = true;
	if (bFireButtonPressed && bCanFire && EquippedWeapon->bAutomatic)
	{
		AProjectileWeapon* proj = Cast<AProjectileWeapon>(EquippedWeapon);
		EquippedWeapon->Fire(HitTarget);
	}
}

void UCombatComponent::EquippedSecondaryWeapon(AWeapon* WeaponToEquip)
{
	if (WeaponToEquip == nullptr || Player == nullptr) return;
	SecondaryWeapon = WeaponToEquip;
	if (SecondaryWeapon->WeaponWidget) SecondaryWeapon->WeaponWidget->SetVisibility(false);
	SecondaryWeapon->SetWeaponState(EWeaponState::EWS_EquippedSecondary);
	const USkeletalMeshSocket* backsocket = Player->GetMesh()->GetSocketByName("backSocket");
	if (!backsocket)
	{
		UE_LOG(LogTemp,Warning,TEXT("Cannot find back socket"));
		return;
	}
	backsocket->AttachActor(SecondaryWeapon,Player->GetMesh());

}


void UCombatComponent::SetFireButtonPressed(bool press)
{
	bFireButtonPressed = press;
	if (Player && bFireButtonPressed && EquippedWeapon && bCanFire)
	{
		Player->PlayFireMontage();
		AProjectileWeapon* proj = Cast<AProjectileWeapon>(EquippedWeapon);
		EquippedWeapon->Fire(HitTarget);
	}
}

void UCombatComponent::SetHUDCrosshairs(float DeltaTime)
{
	if (Player==nullptr) return;
	if (PlayerController == nullptr)
	{
		PlayerController = Cast<ABlasterController>(Player->GetController());
	}
	if (PlayerController)
	{
		if (CurrentHUD == nullptr)
		{
			if (PlayerController) CurrentHUD = Cast<ABlasterHUD>(PlayerController->GetHUD());
		}
		if (EquippedWeapon)
		{
			WeaponPackage.CrosshairBottom = EquippedWeapon->CrosshairBottom;
			WeaponPackage.CrosshairLeft = EquippedWeapon->CrosshairLeft;
			WeaponPackage.CrosshairRight = EquippedWeapon->CrosshairRight;
			WeaponPackage.CrosshairTop = EquippedWeapon->CrosshairTop;
		}
		else
		{
			WeaponPackage.CrosshairBottom = nullptr;
			WeaponPackage.CrosshairLeft = nullptr;
			WeaponPackage.CrosshairRight = nullptr;
			WeaponPackage.CrosshairTop = nullptr;
		}
		// calculate spread
		FVector2D WalkSpeed(0.0f,Player->GetMovementComponent()->GetMaxSpeed());
		FVector2D SpreadFactorRange(0.0f,1.0f);
		FVector PlayerVelocity = Player->GetVelocity();
		PlayerVelocity.Z = 0.f;
		WeaponPackage.CrosshairSpread =	0.8f + FMath::GetMappedRangeValueClamped(WalkSpeed,SpreadFactorRange,PlayerVelocity.Size());


		CurrentHUD->SetHUDPackage(WeaponPackage);
	}
}

