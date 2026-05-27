#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AIAgent.generated.h"

class USmoothingDirectionComponent;
class USteeringBehaviorComponent;
class UWorldPartitionSubsystem;
class USphereComponent;
class UHidingComponent;
class UPawnSensingComponent;

UCLASS()
class STEERINGLAB_API AAIAgent : public ACharacter
{
	GENERATED_BODY()

public:
	AAIAgent();

protected:
	UPROPERTY(EditAnywhere)
	float SeparationRadius = 200.f;

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaSeconds) override;

	UPROPERTY(VisibleAnywhere,Category="AI")
	UPawnSensingComponent* PawnSensingComp;

	UPROPERTY(VisibleAnywhere,Category="AI")
	UHidingComponent* HidingComponent;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	USteeringBehaviorComponent* SteeringBehaviorComponent;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	USmoothingDirectionComponent* SmoothingComp;

	UPROPERTY()
	APawn* CachedTarget = nullptr;

	UPROPERTY()
	TArray<ACharacter*> Neighbors;

	UPROPERTY(VisibleAnywhere, Category = "Flocking")
	USphereComponent* SphereQueryBox;

	UPROPERTY()
	UWorldPartitionSubsystem* WorldPartitionSubsystem;

	UFUNCTION()
	void OtherEnterSphere(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OtherEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

public:	

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	TArray<AActor*> GetNearbyObstacles();

	float GetDistFromObstacle() const;

	void AddSteeringForce(FVector SteeringForce, float DeltaTime);

	TArray<ACharacter*> GetNeighbors();

	
};

