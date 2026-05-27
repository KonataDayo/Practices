// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon.h"

#include "BlasterCharacter.h"
#include "CombatComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"
#include "DrawDebugHelpers.h"
#include "TimerManager.h"
#include "Engine/SkeletalMeshSocket.h"
#include "BulletShell.h"
#include "Blueprint/UserWidget.h"
#include "SwitchWeaponEntryWidget.h"

// Sets default values
AWeapon::AWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	WeaponMesh->SetupAttachment(RootComponent);
	RootComponent = WeaponMesh;
	WeaponMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Block);
	WeaponMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn,ECollisionResponse::ECR_Ignore);

	AreaSphere = CreateDefaultSubobject<USphereComponent>(TEXT("AreaSphere"));
	AreaSphere->SetupAttachment(RootComponent);
	AreaSphere->SetSphereRadius(100.0f);
	AreaSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	AreaSphere->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn,ECollisionResponse::ECR_Overlap);

	WeaponWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("WeaponWidget"));
	WeaponWidget->SetupAttachment(RootComponent);
}

void AWeapon::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ABlasterCharacter* player = Cast<ABlasterCharacter>(OtherActor);
	if (player && WeaponWidget)
	{
		WeaponWidget->SetVisibility(true);
		player->SetOverlappingWeapon(this);
		GEngine->AddOnScreenDebugMessage(-1,3.0f,FColor::Emerald,TEXT("WEAPON SET"),true);
	}
}

void AWeapon::OnQuitOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	ABlasterCharacter* player = Cast<ABlasterCharacter>(OtherActor);
	if (player && WeaponWidget)
	{
		WeaponWidget->SetVisibility(false);
		player->SetOverlappingWeapon(nullptr);
	}
}

void AWeapon::SetWeaponState(EWeaponState newState)
{
	WeaponState = newState;
}

void AWeapon::OnWeaponStateSet()
{
}

void AWeapon::Fire(const FVector& ImpactPoint)
{
	if (Player && Player->FireMontage)
	{
		// particle
		FVector MuzzleLocation = GetWeaponMesh()->GetSocketLocation("b_gun_muzzleflash");
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(),GetParticle(), MuzzleLocation);
		if (Player->Combat)
		{
			Player->Combat->StartFireTimer();
		}
		Player->bJustFired = true;
		float PitchKick = FMath::FRandRange(RecoilPitchMin,RecoilPitchMax);
		float YawKick = FMath::FRandRange(-RecoilYawPositive,RecoilYawPositive);
		Player->AddRecoilOffset(PitchKick,YawKick,0.0f);
	}
	if (ShellType)
	{
		const USkeletalMeshSocket* bulletsocket = GetWeaponMesh()->GetSocketByName("bulletSocket");
		if (!bulletsocket) return;
		if (GetWorld()->SpawnActor<ABulletShell>(ShellType,bulletsocket->GetSocketTransform(GetWeaponMesh())))
		{
			UE_LOG(LogTemp,Warning,TEXT("BulletShellSpawned!"));
		}
	}
}

void AWeapon::CreateWeaponWidget()
{
	if (SwitchEntryWidgetType)
	{
		SwitchPanelEntryWidget = CreateWidget<USwitchWeaponEntryWidget>(GetWorld(),SwitchEntryWidgetType);
		SwitchPanelEntryWidget->SetID(WeaponID);
	}
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	if (WeaponWidget)
	{
		WeaponWidget->SetVisibility(false);
	}
	AreaSphere->OnComponentBeginOverlap.AddDynamic(this,&AWeapon::OnOverlap);
	AreaSphere->OnComponentEndOverlap.AddDynamic(this,&AWeapon::OnQuitOverlap);
}

void AWeapon::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
}

