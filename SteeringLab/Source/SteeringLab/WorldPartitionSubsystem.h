#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "WorldPartitionSubsystem.generated.h"

class ACharacter;

UCLASS()
class STEERINGLAB_API UWorldPartitionSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	// FIntVector as CELL COORDINATES (unit: Cube of CellSize)
	TMap<FIntVector, TArray<TWeakObjectPtr<AActor>>> ActorToKeys;

	TMap<TWeakObjectPtr<AActor>, TArray<FIntVector>> ActorKeyMap;

	TMap<TWeakObjectPtr<AActor>, FIntVector> ActorLastCenter;

	UPROPERTY()
	float CellSize = 100.f;

	float TimeSinceLastUpdate = 0.f;

	float UpdateInterval = 0.1f;

public:

	FIntVector WorldToCell(const FVector& Pos);

	void CollectKeysForAABB(const FBox& AABB, TArray<FIntVector>& OutKeys);

	UFUNCTION(BlueprintCallable)
	void Insert(AActor* Actor);

	void Remove(AActor* Actor);

	FIntVector CalculateCenterOfActor(AActor* Actor);

	UFUNCTION(BlueprintCallable)
	void UpdateIfNecessary(AActor* Actor,float DeltaTime);

	TArray<ACharacter*> GetNeighbors(AActor* Actor, float SearchRadius);
};
