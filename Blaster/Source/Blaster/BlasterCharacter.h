// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "BlasterCharacter.generated.h"

class UFrameComponent;
class UBoxComponent;
class UWeaponSwitchPanel;
class AProjectile;
class AWeapon;
class UCombatComponent;
class USkeletalMeshComponent;
class UAnimMontage;

UCLASS(config=Game)
class ABlasterCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;


public:
	ABlasterCharacter();

	/** Base turn rate, in deg/sec. Other scaling may affect final turn rate. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Camera)
	float BaseTurnRate;

	/** Base look up/down rate, in deg/sec. Other scaling may affect final rate. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Camera)
	float BaseLookUpRate;

	UPROPERTY(VisibleAnywhere,BlueprintReadWrite,Category="WeaponAttributes")
	UCombatComponent* Combat;

	UPROPERTY()
	AWeapon* OverlappingWeapon;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Weapon Attributes")
	bool bEquipped = false;

	UPROPERTY(EditAnywhere)
	UAnimMontage* FireMontage;

	UPROPERTY(VisibleAnywhere)
	bool bCrouchButtonDown;

	UPROPERTY(VisibleAnywhere)
	bool bJumpButtonDown;

	UPROPERTY()
	float CurrentSocketOffset;

	UPROPERTY()
	float ExpectedSocketOffset;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AProjectile> ThrowGrenadeClass;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* GrenadeMeshComp;

	void SetOverlappingWeapon(AWeapon* Weapon);
	void PlayFireMontage();

	FTimerHandle SwitchTimer;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UWeaponSwitchPanel> SwitchPanelType;

	UPROPERTY()
	UWeaponSwitchPanel* SwitchPanel;

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly)
	FRotator RecoilOffset;
	
	void AddRecoilOffset(float pitch,float yaw,float roll);

	UPROPERTY(EditAnywhere)
	float RecoilRecoverTime;

	UPROPERTY(EditAnywhere)
	float MaxRecoil;

	bool bCanRecoverRecoil;

	float RecoilDuration = 0.f;

	bool bJustFired = false;

	bool bIsMovingView = false;

	UFUNCTION(BlueprintCallable)
	UCombatComponent* GetCombatComponent() const;

	// Precise Collision Boxes
	UPROPERTY(VisibleAnywhere)
	UBoxComponent* head;

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* spine_02;

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* calf_l;

	UPROPERTY(VisibleAnywhere)
	UBoxComponent* calf_r;

	UPROPERTY()
	TMap<FName,UBoxComponent*> HitBoxes;
protected:
	void OnResetVR();
	void MoveForward(float Value);
	void MoveRight(float Value);
	void TurnAtRate(float Rate);
	void LookUpAtRate(float Rate);
	void TouchStarted(ETouchIndex::Type FingerIndex, FVector Location);
	void TouchStopped(ETouchIndex::Type FingerIndex, FVector Location);
	void OnEquipButtonPress();
	virtual void BeginPlay() override;
	void OnFireButtonPressed();
	void OnFireButtonReleased();
	void OnMouseScrollUp();
	void OnMouseScrollDown();
	void OnGrenadePressed();
	void OnGrenadeReleased();
	void OnSwitchButtonHold();
	void OnSwitchButtonRelease();
	void SwitchWeaponTimer();
	void UpdateRecoil(float DeltaTime);

	UFUNCTION()
	void OnAimPressed();
	UFUNCTION()
	void OnAimReleased();
protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	// End of APawn interface

	virtual void PostInitializeComponents() override;

	virtual void Tick(float DeltaSeconds) override;

	virtual void PreInitializeComponents() override;

	float LastAppliedPitch;

	FRotator LastControllerRotation;

	bool bIsViewMoving;

	UPROPERTY(VisibleAnywhere)
	UFrameComponent* FrameComponent;

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom;}
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera;}

	void SetEquipped(bool boolean) {bEquipped = boolean;}

	FVector GetGrenadeLocation() const { return GrenadeMeshComp->GetComponentLocation();}


};

