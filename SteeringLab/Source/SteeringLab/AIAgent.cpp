#include "AIAgent.h"
#include "HidingComponent.h"
#include "SmoothingDirectionComponent.h"
#include "SteeringBehaviorComponent.h"
#include "WorldPartitionSubsystem.h"
#include "Components/SphereComponent.h"
#include "Engine/Engine.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/PawnSensingComponent.h"

AAIAgent::AAIAgent()
{
	PrimaryActorTick.bCanEverTick = true;
	PawnSensingComp = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensingComponent"));
	HidingComponent = CreateDefaultSubobject<UHidingComponent>(TEXT("HidingComponent"));
	SphereQueryBox = CreateDefaultSubobject<USphereComponent>(TEXT("SphereQueryBox"));
	SphereQueryBox->SetupAttachment(RootComponent);
	SteeringBehaviorComponent = CreateDefaultSubobject<USteeringBehaviorComponent>(TEXT("SteeringBehaviorComponent"));
	SmoothingComp = CreateDefaultSubobject<USmoothingDirectionComponent>(TEXT("SmoothingDirectionComponent"));
}

void AAIAgent::BeginPlay()
{
	Super::BeginPlay();
	CachedTarget = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	// Overlap Box Callback
	/*
	if (SphereQueryBox)
	{
		SphereQueryBox->OnComponentBeginOverlap.AddDynamic(this,&AAIAgent::OtherEnterSphere);
		SphereQueryBox->OnComponentEndOverlap.AddDynamic(this,&AAIAgent::OtherEndOverlap);
		// MANUALLY UPDATE NEIGHBORS AT THE VERY BEGINNING SO THAT IT'LL JUST WORK FINE FROM THE START
		SphereQueryBox->UpdateOverlaps(); // 强制刷新 overlap 数据
		TArray<AActor*> Overlaps;
		SphereQueryBox->GetOverlappingActors(Overlaps, ACharacter::StaticClass());
		for (AActor* A : Overlaps)
		{
			if (A && A != this)
			{
				if (ACharacter* C = Cast<ACharacter>(A)) Neighbors.Add(C);
			}
		}
	}
	*/

	// Spatial Hash Initialization
	/*
	if (!WorldPartitionSubsystem && GetWorld())
	{
		WorldPartitionSubsystem = GetWorld()->GetSubsystem<UWorldPartitionSubsystem>();
	}
	WorldPartitionSubsystem->Insert(this);
	UE_LOG(LogTemp,Warning,TEXT("[%s] Init World Cell Position"),*GetName());
	*/
}

void AAIAgent::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	/*
	if (WorldPartitionSubsystem) WorldPartitionSubsystem->UpdateIfNecessary(this,DeltaSeconds);
	else UE_LOG(LogTemp,Error,TEXT("[%s] World Partition Subsystem is NULL!"));
	*/
	if (SmoothingComp)
	{
		SmoothingComp->Update(this,DeltaSeconds);
	}
	if (SteeringBehaviorComponent && CachedTarget)
	{
		if (AController* PC = GetController())
		{
			bool bSight = PC->LineOfSightTo(CachedTarget);
			if (bSight) SteeringBehaviorComponent->TurnBehaviorOn(ESteeringType::EST_Pursuit);
			else SteeringBehaviorComponent->TurnBehaviorOff(ESteeringType::EST_Pursuit);
			UE_LOG(LogTemp,Warning,TEXT("SIGHT: %d"),bSight);
		}
		FVector f = SteeringBehaviorComponent->Calculate(CachedTarget,this);
		AddSteeringForce(f,DeltaSeconds);
	}
	else
	{
		UE_LOG(LogTemp,Error,TEXT("[%s]SteeringBehaviorComp NULL"),*GetName());
	}
}

void AAIAgent::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

TArray<AActor*> AAIAgent::GetNearbyObstacles()
{
	if (!HidingComponent)
	{
		UE_LOG(LogTemp,Error,TEXT("[%s]HidingComponent is NULL"),*GetName());
		return TArray<AActor*>();
	}
	return HidingComponent->GetObstacleArray();
}

float AAIAgent::GetDistFromObstacle() const
{
	if (!HidingComponent)
	{
		UE_LOG(LogTemp, Error, TEXT("[%s]HidingComponent is NULL"), *GetName());
		return 0.f;
	}
	return HidingComponent->GetDistFromObstacle();
}

void AAIAgent::AddSteeringForce(FVector SteeringForce,float DeltaTime)
{
	if (SteeringForce.IsNearlyZero() || !SmoothingComp)
	{
		//UE_LOG(LogTemp,Warning,TEXT("[%s]SteeringForce is nearly ZERO!"),*GetName());
		return;
	}
	//UE_LOG(LogTemp,Warning,TEXT("[%s] SteeringForce:%f,%f,%f"),*GetName(),SteeringForce.X, SteeringForce.Y, SteeringForce.Z);

	// v = v0 + at
	constexpr float SteeringSpeedLevel = 800.f;
	FVector Acceleration = SteeringForce * SteeringSpeedLevel;
	FVector CurrentVelocity = GetCharacterMovement()->Velocity;
	FVector NewVelocity = CurrentVelocity + Acceleration * DeltaTime;

	// truncated max speed
	float MaxSpeed = GetCharacterMovement()->MaxWalkSpeed;
	if (MaxSpeed <= 0.f) MaxSpeed = 600.f;
	NewVelocity = NewVelocity.GetClampedToMaxSize(MaxSpeed);

	if (NewVelocity.ContainsNaN())
	{
		UE_LOG(LogTemp, Error, TEXT("[%s] NewVelocity invalid, skipping."), *GetName());
		return;
	}

	FVector MoveDir = NewVelocity.GetSafeNormal();
	float MoveScale = NewVelocity.Size() / MaxSpeed; // 0..1

	FVector RecentDir = SmoothingComp->CalculateSmoothedDir();
	FVector SmoothedDir = FMath::Lerp(RecentDir,MoveDir,1.0f);

	//AddMovementInput(MoveDir, MoveScale);
	AddMovementInput(SmoothedDir,MoveScale);
}

TArray<ACharacter*> AAIAgent::GetNeighbors()
{
	/*
	if (WorldPartitionSubsystem)
	{
		TArray<ACharacter*> Tmp = WorldPartitionSubsystem->GetNeighbors(this, SeparationRadius);
		return Tmp;
	}
	*/
	return Neighbors;
}

void AAIAgent::OtherEnterSphere(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor)
	{
		ACharacter* NewNBor = Cast<ACharacter>(OtherActor);
		if (NewNBor) Neighbors.Add(NewNBor);
	}
}

void AAIAgent::OtherEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!OtherActor) return;
	if (ACharacter* LeavingCharacter = Cast<ACharacter>(OtherActor))
	{
		if (Neighbors.Contains(LeavingCharacter)) Neighbors.Remove(LeavingCharacter);
	}
}
