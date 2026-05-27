// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#include "BackpackCharacter.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"

#include "Interactable.h"
#include "GameplayController.h"

#include "GameFramework/SpringArmComponent.h"

//////////////////////////////////////////////////////////////////////////
// ABackpackCharacter

ABackpackCharacter::ABackpackCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// set our turn rates for input
	BaseTurnRate = 45.f;
	BaseLookUpRate = 45.f;

	// Don't rotate when the controller rotates. Let that just affect the camera.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true; // Character moves in the direction of input...	
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f); // ...at this rotation rate
	GetCharacterMovement()->JumpZVelocity = 600.f;
	GetCharacterMovement()->AirControl = 0.2f;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 300.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named MyCharacter (to avoid direct content references in C++)
}

//////////////////////////////////////////////////////////////////////////
// Input

void ABackpackCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	// Set up gameplay key bindings
	check(PlayerInputComponent);
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);

	PlayerInputComponent->BindAxis("MoveForward", this, &ABackpackCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &ABackpackCharacter::MoveRight);

	// We have 2 versions of the rotation bindings to handle different kinds of devices differently
	// "turn" handles devices that provide an absolute delta, such as a mouse.
	// "turnrate" is for devices that we choose to treat as a rate of change, such as an analog joystick
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("TurnRate", this, &ABackpackCharacter::TurnAtRate);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
	PlayerInputComponent->BindAxis("LookUpRate", this, &ABackpackCharacter::LookUpAtRate);

	// handle touch devices
	PlayerInputComponent->BindTouch(IE_Pressed, this, &ABackpackCharacter::TouchStarted);
	PlayerInputComponent->BindTouch(IE_Released, this, &ABackpackCharacter::TouchStopped);

	// VR headset functionality
	PlayerInputComponent->BindAction("ResetVR", IE_Pressed, this, &ABackpackCharacter::OnResetVR);
}

//TODO: draw debug tracing line
void ABackpackCharacter::CheckForInterables()
{
	FHitResult HitResult;
	FVector StartTrace = FollowCamera->GetComponentLocation();
	FVector EndTrace = (FollowCamera->GetForwardVector() * 550.0f) + StartTrace;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	//cause we're in the pawn just use GetController and cast it to get a REF
	AGameplayController* MyController = Cast<AGameplayController>(GetController());
	if (MyController)
	{
		if (GetWorld()->LineTraceSingleByChannel(HitResult,StartTrace,EndTrace,ECC_Visibility,QueryParams))
		{
			//Check if the item we hit was an Interactable item
			if (AInteractable* Interactable = Cast<AInteractable>(HitResult.GetActor()))
			{
				//set Interactable in our sight
				MyController->CurrentInteractable = Interactable;
				return;
			}
		}
		//if we didn't hit anything, or the thing we hit was not an Interactable, set the CurrentInteractable to nullptr
		 else MyController->CurrentInteractable = nullptr;
	}
}

FVector ABackpackCharacter::GetRandomLocationAround(float Radius /*= 500.0f*/)
{
	//Random angle
	float Theta = FMath::RandRange(0.0f,2*PI);
	//Random Radius
	float RandomRadius = FMath::RandRange(0.0f, Radius);
	//Location, Z decides by line tracing method
	FVector PlayLocation = this->GetActorLocation();
	float X = RandomRadius * FMath::Cos(Theta) + PlayLocation.X;
	float Y = RandomRadius * FMath::Sin(Theta) + PlayLocation.Y;
	//line tracing
	FHitResult HitResult;
	TArray<FHitResult>HitResults;
	FVector StartTrace = FVector(X,Y,PlayLocation.Z);
	FVector EndTrace = StartTrace - FVector(0.0f,0.0f,1000.0f);
	FCollisionQueryParams CollisionParams;
	CollisionParams.AddIgnoredActor(this);
	bool bHitSucceeded = GetWorld()->SweepMultiByChannel(HitResults,StartTrace,EndTrace, FQuat::Identity, ECC_WorldStatic, FCollisionShape::MakeSphere(50.0f), CollisionParams);
	if (bHitSucceeded)
	{
		float Z = HitResult.ImpactPoint.Z;
		return FVector(X,Y,Z);
	}
	else return FVector(X,Y,StartTrace.Z-100.0f);
}

void ABackpackCharacter::OnResetVR()
{
	UHeadMountedDisplayFunctionLibrary::ResetOrientationAndPosition();
}

void ABackpackCharacter::TouchStarted(ETouchIndex::Type FingerIndex, FVector Location)
{
		Jump();
}

void ABackpackCharacter::TouchStopped(ETouchIndex::Type FingerIndex, FVector Location)
{
		StopJumping();
}

void ABackpackCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//line tracing : check whether there are Interactable items
	CheckForInterables();
}

void ABackpackCharacter::TurnAtRate(float Rate)
{
	// calculate delta for this frame from the rate information
	AddControllerYawInput(Rate * BaseTurnRate * GetWorld()->GetDeltaSeconds());
}

void ABackpackCharacter::LookUpAtRate(float Rate)
{
	// calculate delta for this frame from the rate information
	AddControllerPitchInput(Rate * BaseLookUpRate * GetWorld()->GetDeltaSeconds());
}

void ABackpackCharacter::MoveForward(float Value)
{
	if ((Controller != NULL) && (Value != 0.0f))
	{
		// find out which way is forward
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void ABackpackCharacter::MoveRight(float Value)
{
	if ( (Controller != NULL) && (Value != 0.0f) )
	{
		// find out which way is right
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
	
		// get right vector 
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		// add movement in that direction
		AddMovementInput(Direction, Value);
	}
}
