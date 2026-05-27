// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "BlasterHUD.h"
#include "CombatComponent.generated.h"

#define TRACE_LENGTH 80000.0f

class ABlasterHUD;
class AHUD;
class ABlasterController;
class ABlasterCharacter;
class AWeapon;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BLASTER_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UCombatComponent();
	friend class ABlasterCharacter;

	void StartFireTimer();

	void FireTimerFinished();

	void EquippedSecondaryWeapon(AWeapon* WeaponToEquip);
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	void EquipWeapon(AWeapon* WeaponToEquip);

	void TraceUnderCrosshairs(FHitResult& HitResult);

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	UPROPERTY()
	AWeapon* EquippedWeapon;
	UPROPERTY()
	AWeapon* SecondaryWeapon;
	UPROPERTY(VisibleAnywhere)
	TArray<AWeapon*> WeaponInventory;

	UPROPERTY(VisibleAnywhere)
	ABlasterCharacter* Player;
	UPROPERTY(VisibleAnywhere)
	ABlasterController* PlayerController;
	UPROPERTY(VisibleAnywhere)
	ABlasterHUD* CurrentHUD;


	void SetFireButtonPressed(bool press);
	void SetHUDCrosshairs(float DeltaTime);

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	bool bAiming;

	void AddToCurrentWeaponIndex(int amount);

	void SwitchWeapon();

	void OnSwitchTimerUp();

	void ThrowGrenade();

private:
	UPROPERTY()
	bool bFireButtonPressed;
	// where crosshair hits
	UPROPERTY()
	FVector HitTarget;

	UPROPERTY(VisibleAnywhere)
	FHUDPackage WeaponPackage;

	UPROPERTY(VisibleAnywhere)
	FTimerHandle FireTimer;

	UPROPERTY()
	bool bCanFire = true;

	UPROPERTY(VisibleAnywhere)
	uint32 CurrentWeaponIndex;

	UPROPERTY(EditAnywhere)
	float SwitchInterval = 0.5f;

	UPROPERTY()
	FTimerHandle SwitchTimer;

	UPROPERTY()
	bool bCanSwitchWeapon = true;
};


