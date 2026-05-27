// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#include "BlasterCharacter.h"

#include "CombatComponent.h"
#include "HeadMountedDisplayFunctionLibrary.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "Weapon.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/Engine.h"
#include "Kismet/KismetMathLibrary.h"
#include "Blaster.h"
#include "FrameComponent.h"
#include "SwitchWeaponEntryWidget.h"
#include "TimerManager.h"
#include "WeaponSwitchPanel.h"
#include "Kismet/GameplayStatics.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"

//////////////////////////////////////////////////////////////////////////
// ABlasterCharacter

ABlasterCharacter::ABlasterCharacter()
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

	Combat = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
	if (Combat)
	{
		Combat->RegisterComponent();
		AddOwnedComponent(Combat);
		UE_LOG(LogTemp,Warning,TEXT("Force Register Component"));
	}

	CurrentSocketOffset = CameraBoom->SocketOffset.X;
	ExpectedSocketOffset = CameraBoom->SocketOffset.X;
	bUseControllerRotationYaw = false;

	GetMesh()->SetCollisionObjectType(ECC_SkeletalMesh);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	GrenadeMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GrenadeMeshComp"));
	GrenadeMeshComp->SetupAttachment(RootComponent);

	head = CreateDefaultSubobject<UBoxComponent>(TEXT("head"));
	spine_02 = CreateDefaultSubobject<UBoxComponent>(TEXT("spine_02"));
	calf_l = CreateDefaultSubobject<UBoxComponent>(TEXT("calf_l"));
	calf_r = CreateDefaultSubobject<UBoxComponent>(TEXT("calf_r"));
	if (GetMesh())
	{
		if (head) head->AttachToComponent(GetMesh(),FAttachmentTransformRules::SnapToTargetNotIncludingScale,TEXT("head"));
		if (spine_02) spine_02->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("spine_02"));
		if (calf_l) calf_l->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("calf_l"));
		if (calf_r) calf_r->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("calf_r"));
	}
	HitBoxes.Add(FName("head"),head);
	HitBoxes.Add(FName("spine_02"),spine_02);
	HitBoxes.Add(FName("calf_l"),calf_l);
	HitBoxes.Add(FName("calf_r"),calf_r);

	FrameComponent = CreateDefaultSubobject<UFrameComponent>(TEXT("FrameComponent"));
}

//////////////////////////////////////////////////////////////////////////
// Input

void ABlasterCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	// Set up gameplay key bindings
	check(PlayerInputComponent);
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);

	PlayerInputComponent->BindAxis("MoveForward", this, &ABlasterCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &ABlasterCharacter::MoveRight);

	// We have 2 versions of the rotation bindings to handle different kinds of devices differently
	// "turn" handles devices that provide an absolute delta, such as a mouse.
	// "turnrate" is for devices that we choose to treat as a rate of change, such as an analog joystick
	PlayerInputComponent->BindAxis("Turn", this, &APawn::AddControllerYawInput);
	PlayerInputComponent->BindAxis("TurnRate", this, &ABlasterCharacter::TurnAtRate);
	PlayerInputComponent->BindAxis("LookUp", this, &APawn::AddControllerPitchInput);
	PlayerInputComponent->BindAxis("LookUpRate", this, &ABlasterCharacter::LookUpAtRate);

	// handle touch devices
	PlayerInputComponent->BindTouch(IE_Pressed, this, &ABlasterCharacter::TouchStarted);
	PlayerInputComponent->BindTouch(IE_Released, this, &ABlasterCharacter::TouchStopped);

	// VR headset functionality
	PlayerInputComponent->BindAction("ResetVR", IE_Pressed, this, &ABlasterCharacter::OnResetVR);

	PlayerInputComponent->BindAction("Equip",IE_Pressed,this,&ABlasterCharacter::OnEquipButtonPress);
	PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &ABlasterCharacter::OnFireButtonPressed);
	PlayerInputComponent->BindAction("Fire", IE_Released, this, &ABlasterCharacter::OnFireButtonReleased);
	PlayerInputComponent->BindAction("Aim",IE_Pressed,this,&ABlasterCharacter::OnAimPressed);
	PlayerInputComponent->BindAction("Aim", IE_Released, this, &ABlasterCharacter::OnAimReleased);
	PlayerInputComponent->BindAction("MouseWheelUp",IE_Pressed,this,&ABlasterCharacter::OnMouseScrollUp);
	PlayerInputComponent->BindAction("MouseWheelDown",IE_Pressed,this,&ABlasterCharacter::OnMouseScrollDown);
	PlayerInputComponent->BindAction("TossGrenade",IE_Pressed,this,&ABlasterCharacter::OnGrenadePressed);
	PlayerInputComponent->BindAction("TossGrenade", IE_Released, this, &ABlasterCharacter::OnGrenadeReleased);
	PlayerInputComponent->BindAction("SwitchWeapon",IE_Pressed,this,&ABlasterCharacter::OnSwitchButtonHold);
	PlayerInputComponent->BindAction("SwitchWeapon",IE_Released,this,&ABlasterCharacter::OnSwitchButtonRelease);
}

void ABlasterCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	if (Combat)
	{
		Combat->Player = this;
	}
}

void ABlasterCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (GetVelocity().Size()!=0 || Combat->bAiming)
	{
		FRotator actorRot = GetActorRotation();
		FRotator desiredRot = FRotator(actorRot.Pitch,GetControlRotation().Yaw,actorRot.Roll);
		SetActorRotation(FMath::RInterpTo(actorRot,desiredRot,DeltaSeconds,0.1f));
	}
	if (!FMath::IsNearlyEqual(CurrentSocketOffset,ExpectedSocketOffset,0.1f))
	{
		CurrentSocketOffset = UKismetMathLibrary::FInterpTo(CurrentSocketOffset,ExpectedSocketOffset,DeltaSeconds,5.0f);
		CameraBoom->SocketOffset.X = CurrentSocketOffset;
	}
	if (GetControlRotation() - LastControllerRotation != FRotator::ZeroRotator) bIsViewMoving = true;
	else bIsViewMoving = false;
	LastControllerRotation = GetControlRotation();
	UpdateRecoil(DeltaSeconds);
}

void ABlasterCharacter::PreInitializeComponents()
{
	Super::PreInitializeComponents();
	if (!Combat)
	{
		UE_LOG(LogTemp,Warning,TEXT("Combat is nullptr in PreInitializeComponents"))
		Combat = NewObject<UCombatComponent>(this);
		Combat->RegisterComponent();
	}
	else UE_LOG(LogTemp, Warning, TEXT("Combat is GOOD in PreInitializeComponents"));
}

void ABlasterCharacter::UpdateRecoil(float DeltaTime)
{
	if (Combat == nullptr || Combat->EquippedWeapon == nullptr) return;
	if (bJustFired)
	{
		bCanRecoverRecoil = false;
		RecoilDuration = 0.0f;
		bJustFired = false;
	}
	else
	{
		RecoilDuration += DeltaTime;
		if (RecoilDuration >= Combat->EquippedWeapon->GetRecoilDuration())
		{
			bCanRecoverRecoil = true;
		}
	}

	if (bCanRecoverRecoil && RecoilOffset.Pitch != 0 && bIsViewMoving == false)
	{
		float SpeedFactor = FMath::Clamp(RecoilOffset.Pitch/Combat->EquippedWeapon->GetRecoilMinPitch(),0.2f,1.0f);
		float InterpSpeed = Combat->EquippedWeapon->GetInterpRate() * SpeedFactor;
		RecoilOffset.Pitch = FMath::Clamp(FMath::FInterpTo(RecoilOffset.Pitch,0.0f,DeltaTime,InterpSpeed),0.0f,30.f);
	}
	if (bCanRecoverRecoil && bIsMovingView) RecoilOffset = FRotator::ZeroRotator;

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		PC->AddPitchInput(- RecoilOffset.Pitch + LastAppliedPitch);
		LastAppliedPitch = RecoilOffset.Pitch;
	}
}

void ABlasterCharacter::AddRecoilOffset(float pitch, float yaw, float roll)
{
	RecoilOffset.Yaw = FMath::Clamp(RecoilOffset.Yaw + yaw,0.f,MaxRecoil);
	RecoilOffset.Pitch = FMath::Clamp(RecoilOffset.Pitch + pitch, 0.f, MaxRecoil);
	RecoilOffset.Roll = FMath::Clamp(RecoilOffset.Roll + roll, 0.f, MaxRecoil);
}

UCombatComponent* ABlasterCharacter::GetCombatComponent() const
{
	if (Combat == nullptr)
	{
		return nullptr;
	}
	return Combat;
}

void ABlasterCharacter::OnResetVR()
{
	UHeadMountedDisplayFunctionLibrary::ResetOrientationAndPosition();
}

void ABlasterCharacter::TouchStarted(ETouchIndex::Type FingerIndex, FVector Location)
{
		Jump();
}

void ABlasterCharacter::TouchStopped(ETouchIndex::Type FingerIndex, FVector Location)
{
		StopJumping();
}

void ABlasterCharacter::OnEquipButtonPress()
{
	UE_LOG(LogTemp, Warning, TEXT("EQUIP PRESSED"));
	if (Combat == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("Combat Nullptr"));
	}
	if (SwitchPanel == nullptr)
	{
		UE_LOG(LogTemp,Warning,TEXT("SwitchPanel is nullptr"));
		if (SwitchPanelType)
		{
			SwitchPanel = CreateWidget<UWeaponSwitchPanel>(GetWorld(),SwitchPanelType);
			UE_LOG(LogTemp, Warning, TEXT("SwitchPanel created"));
			SwitchPanel->AddToViewport();
			SwitchPanel->SetVisibility(ESlateVisibility::Hidden);
		}
	}
	else UE_LOG(LogTemp, Warning, TEXT("SwitchPanel is NOT nullptr"));
	if (OverlappingWeapon && Combat)
	{
		Combat->EquipWeapon(OverlappingWeapon);
		UE_LOG(LogTemp, Warning, TEXT("Enter Equip try"));
		if (OverlappingWeapon->GetWeaponWidget() == nullptr)
		{
			OverlappingWeapon->CreateWeaponWidget();
			UE_LOG(LogTemp,Warning,TEXT("Create Widget for weapon!"));
		}
		ensure(SwitchPanel);
		SwitchPanel->AddChildToWidget(OverlappingWeapon->GetWeaponWidget());
	}
}

void ABlasterCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (!Combat)
	{
		UE_LOG(LogTemp, Error, TEXT("Combat is null in BeginPlay!"));
		Combat = NewObject<UCombatComponent>(this, TEXT("DynamicCombat"));
		Combat->RegisterComponent(); // 注册到 Actor
		Combat->Player = this;
		UE_LOG(LogTemp,Warning,TEXT("Fixed"));
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1,3.0f,FColor::Green,TEXT("Combat Create Successfully"));
	}
	if (GrenadeMeshComp)
	{
		GrenadeMeshComp->AttachToComponent(GetMesh(),FAttachmentTransformRules::SnapToTargetIncludingScale,"upperarm_rSocket");
		GrenadeMeshComp->SetVisibility(false);
	}
	if (FrameComponent)
	{
		FrameComponent->SetCharacter(this);
	}
}

void ABlasterCharacter::OnFireButtonPressed()
{
	if (Combat)
	{
		Combat->SetFireButtonPressed(true);
		UE_LOG(LogTemp, Warning, TEXT("Fire"));
	}
}

void ABlasterCharacter::OnFireButtonReleased()
{
	if (Combat && FireMontage)
	{
		Combat->SetFireButtonPressed(false);
	}
	GEngine->AddOnScreenDebugMessage(-1,3.0f,FColor::Emerald,TEXT("Released"));
}

void ABlasterCharacter::OnMouseScrollUp()
{
	if (Combat)
	{
		Combat->AddToCurrentWeaponIndex(-1);
		Combat->SwitchWeapon();
	}
}

void ABlasterCharacter::OnMouseScrollDown()
{
	if (Combat)
	{
		Combat->AddToCurrentWeaponIndex(1);
		Combat->SwitchWeapon();
	}
}

void ABlasterCharacter::OnGrenadePressed()
{
	GrenadeMeshComp->SetVisibility(true);
}

void ABlasterCharacter::OnGrenadeReleased()
{
	if (Combat)
	{
		Combat->ThrowGrenade();
	}
}

void ABlasterCharacter::OnSwitchButtonHold()
{
	if (!Combat) return;
	if (Combat->EquippedWeapon == nullptr) return;
	GetController()->GetWorldTimerManager().SetTimer(SwitchTimer,this,&ABlasterCharacter::SwitchWeaponTimer,1.3f);
}

void ABlasterCharacter::OnSwitchButtonRelease()
{
	GetController()->GetWorldTimerManager().ClearTimer(SwitchTimer);
	if (UGameplayStatics::GetGlobalTimeDilation(GetWorld()) != 1.0f)
	{
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(),1.0f);
	}
	if (SwitchPanel) SwitchPanel->SetVisibility(ESlateVisibility::Hidden);
}

void ABlasterCharacter::SwitchWeaponTimer()
{
	UE_LOG(LogTemp,Warning,TEXT("HELD Q"));
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(),0.1f);
	if (Combat == nullptr) return;
	for (AWeapon* weapon : Combat->WeaponInventory)
	{
		if (!weapon) continue;
		// 初步思路：在weapon中存对应的UMG，一一对应，然后显示在转盘中即可
		GEngine->AddOnScreenDebugMessage(-1,3.0f,FColor::Emerald,weapon->GetWeaponID().ToString());
		//if (weapon->GetWeaponWidget() == nullptr) continue;
		//SwitchPanel->AddChildToWidget(weapon->GetWeaponWidget());
		//weapon->GetWeaponWidget()->SetVisibility(ESlateVisibility::Visible);
		//weapon->GetWeaponWidget()->AddToViewport();
	}
	SwitchPanel->SetVisibility(ESlateVisibility::Visible);
}

void ABlasterCharacter::OnAimPressed()
{
	if (Combat && bEquipped)
	{
		Combat->bAiming = true;
	}
	ExpectedSocketOffset = 150.f;
	bUseControllerRotationYaw = true;
	GetCharacterMovement()->MaxWalkSpeed = 200.f; 
}

void ABlasterCharacter::OnAimReleased()
{
	if (Combat && bEquipped)
	{
		Combat->bAiming = false;
	}
	ExpectedSocketOffset = 70.f;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->MaxWalkSpeed = 600.f;
}

void ABlasterCharacter::PlayFireMontage()
{
	if (FireMontage)
	{
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance)
		{
			AnimInstance->Montage_Play(FireMontage);
			AnimInstance->Montage_JumpToSection(FName("RifleHip"));
		}
	}
}

void ABlasterCharacter::SetOverlappingWeapon(AWeapon* Weapon)
{
	OverlappingWeapon = Weapon;
}

void ABlasterCharacter::TurnAtRate(float Rate)
{
	// calculate delta for this frame from the rate information
	AddControllerYawInput(Rate * BaseTurnRate * GetWorld()->GetDeltaSeconds());
	
}

void ABlasterCharacter::LookUpAtRate(float Rate)
{
	// calculate delta for this frame from the rate information
	AddControllerPitchInput(Rate * BaseLookUpRate * GetWorld()->GetDeltaSeconds());
}

void ABlasterCharacter::MoveForward(float Value)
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

void ABlasterCharacter::MoveRight(float Value)
{
	if ( (Controller != NULL) && (Value != 0.0f) )
	{
		// find out which way is right
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
	
		// get right vector 
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		const FVector RightVec = FRotationMatrix(Rotation).GetUnitAxis(EAxis::Y);
		// add movement in that direction
		AddMovementInput(RightVec, Value);
	}
}
