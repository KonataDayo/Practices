// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"

#include "Components/BoxComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundCue.h"
#include "Blaster.h"

// Sets default values
AProjectile::AProjectile()
{
	PrimaryActorTick.bCanEverTick = true;
	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	RootComponent = CollisionBox;

	CollisionBox->SetNotifyRigidBodyCollision(true);
	CollisionBox->BodyInstance.bNotifyRigidBodyCollision = true;

	CollisionBox->SetSimulatePhysics(false);

	// set the type of collision object of itself
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionBox->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	CollisionBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	CollisionBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility,ECollisionResponse::ECR_Block);
	CollisionBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldStatic, ECollisionResponse::ECR_Block);
	//CollisionBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
	CollisionBox->SetCollisionResponseToChannel(ECC_SkeletalMesh,ECollisionResponse::ECR_Block);
	ProjectileMovementComp = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovementComp->bRotationFollowsVelocity = true;
	ProjectileMovementComp->UpdatedComponent = CollisionBox;
}

void AProjectile::BeginPlay()
{
	Super::BeginPlay();
	CollisionBox->OnComponentHit.AddDynamic(this, &AProjectile::OnHit);
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this,&AProjectile::OnOverlap);

	/*FPredictProjectilePathParams params;
	params.ActorsToIgnore.Add(this);
	params.DrawDebugTime = 5.f;
	params.DrawDebugType = EDrawDebugTrace::ForDuration;
	params.MaxSimTime = 10.f;
	params.ProjectileRadius = 5.f;
	params.TraceChannel = ECollisionChannel::ECC_PhysicsBody;
	params.StartLocation = GetActorLocation();
	params.LaunchVelocity = GetActorForwardVector() * ProjectileMovementComp->GetMaxSpeed();
	FPredictProjectilePathResult PathResult;
	UGameplayStatics::PredictProjectilePath(this,params,PathResult);*/
}

void AProjectile::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	FVector NormalImpulse, const FHitResult& Hit)
{
	//GEngine->AddOnScreenDebugMessage(-1,3.0f,FColor::Red,TEXT("On Hit"));
	Destroy();
}

void AProjectile::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Overlapped!"));
	Destroy();
	if (OtherActor)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green,
			FString::Printf(TEXT("Overlapped with: %s"), *OtherActor->GetName()));
	}
	GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green,TEXT("Overlapped"));
}

void AProjectile::Destroyed()
{
	//GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("Destroyed"));
	if (Sound)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(),Sound,GetActorLocation(),GetActorRotation());
	}
	Super::Destroyed();
}

void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}

