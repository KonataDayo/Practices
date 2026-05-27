#include "WorldPartitionSubsystem.h"
#include "GameFramework/Actor.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"

// Get COORDINATES of the FVector parameter
FIntVector UWorldPartitionSubsystem::WorldToCell(const FVector& Pos)
{
	return FIntVector(
		FMath::FloorToInt(Pos.X / CellSize),
		FMath::FloorToInt(Pos.Y / CellSize),
		FMath::FloorToInt(Pos.Z / CellSize)
	);
}

void UWorldPartitionSubsystem::CollectKeysForAABB(const FBox& AABB, TArray<FIntVector>& OutKeys)
{
	OutKeys.Reset();
	FIntVector MinCell = WorldToCell(AABB.Min);
	FIntVector MaxCell = WorldToCell(AABB.Max);
	OutKeys.Reset();
	for (int32 x = MinCell.X; x <= MaxCell.X; ++x)
	{
		for (int32 y = MinCell.Y; y <= MaxCell.Y; ++y)
		{
			for (int32 z = MinCell.Z; z <= MaxCell.Z; ++z)
			{
				FVector c = AABB.GetCenter();
				FVector r = FVector(
					c.X + x * CellSize,
					c.Y + y * CellSize,
					c.Z + z * CellSize
				);
				OutKeys.Add(WorldToCell(r));
			}
		}
	}
}

void UWorldPartitionSubsystem::Insert(AActor* Actor)
{
	if (!Actor) return;
	FBox AABB = Actor->GetComponentsBoundingBox();
	TArray<FIntVector>Keys;
	CollectKeysForAABB(AABB,Keys);

	TWeakObjectPtr<AActor> WeakA(Actor);
	for (FIntVector Key : Keys)
	{
		// Add actor at the right cell
		TArray<TWeakObjectPtr<AActor>>& Arr = ActorToKeys.FindOrAdd(Key);
		Arr.AddUnique(WeakA);
	}

	ActorKeyMap.FindOrAdd(WeakA) = Keys;

	FIntVector NewPos = WorldToCell(Actor->GetActorLocation());
	ActorLastCenter.FindOrAdd(WeakA) = NewPos;
}

void UWorldPartitionSubsystem::Remove(AActor* Actor)
{
	if (!Actor) return;
	TWeakObjectPtr<AActor> WeakA(Actor);
	TArray<FIntVector>* RegisteredKeys = ActorKeyMap.Find(WeakA);
	if (!RegisteredKeys) return;

	for (FIntVector Key : *RegisteredKeys)
	{
		if (TArray<TWeakObjectPtr<AActor>>* Arr = ActorToKeys.Find(Key)) 
		{
			Arr->Remove(WeakA);
			if (Arr->Num() == 0)
			{
				ActorToKeys.Remove(Key);
			}
		}
	}

	ActorKeyMap.Remove(WeakA);
	ActorLastCenter.Remove(WeakA);
}

FIntVector UWorldPartitionSubsystem::CalculateCenterOfActor(AActor* Actor)
{
	if (!Actor) return FIntVector::ZeroValue;
	return WorldToCell(Actor->GetActorLocation());
}

void UWorldPartitionSubsystem::UpdateIfNecessary(AActor* Actor,float DeltaTime)
{
	if (!Actor) return;

	TimeSinceLastUpdate += DeltaTime;
	if (TimeSinceLastUpdate < UpdateInterval) return;
	TimeSinceLastUpdate = 0.f;

	TWeakObjectPtr<AActor> WeakA(Actor);
	FIntVector NewCellPos = WorldToCell(Actor->GetActorLocation());

	if (!ActorLastCenter.Contains(Actor))
	{
		ActorLastCenter.Add(WeakA,NewCellPos);
		if (!ActorKeyMap.Contains(WeakA))
		{
			Insert(Actor);
			return;
		}
	}

	FIntVector OldCellPos = ActorLastCenter[Actor];
	if (NewCellPos == OldCellPos) return;

	// update
	Remove(Actor);
	Insert(Actor);

}

TArray<ACharacter*> UWorldPartitionSubsystem::GetNeighbors(AActor* Actor,float SearchRadius)
{
	TArray<ACharacter*> NBors;
	if (!Actor || SearchRadius < 0.f) 
	{
		UE_LOG(LogTemp, Warning, TEXT("[GetNeighbors]return due to invalid actor or negative search radius"));
		return NBors;
	}
	int32 ExtendedCells = FMath::Max(1,FMath::FloorToInt(SearchRadius / CellSize));
	FVector AVector = Actor->GetActorLocation();

	for (int32 x = -ExtendedCells; x <= ExtendedCells; ++x)
	{
		for (int32 y = -ExtendedCells; y <= ExtendedCells; ++y)
		{
			FVector ActorOffsetPos = FVector(
					AVector.X + x * CellSize,
					AVector.Y + y * CellSize,
					AVector.Z
				);
			FIntVector NewPosKey = WorldToCell(ActorOffsetPos);
			if (TArray<TWeakObjectPtr<AActor>>* Arr = ActorToKeys.Find(NewPosKey))
			{
				for (const TWeakObjectPtr<AActor>& nb : *Arr)
				{
					if (!nb.Get() || nb.Get() == Actor || NBors.Contains(nb)) 
					{
						continue;
					}
					if (FVector::Dist(AVector, nb.Get()->GetActorLocation()) > SearchRadius) 
					{
						continue;
					}
					if (ACharacter* Character = Cast<ACharacter>(nb.Get())) {
						NBors.Add(Character);
					}
				}
			}
			else UE_LOG(LogTemp, Warning, TEXT("[GetNeighbors]Arr NULL"));
		}
	}
	return NBors;
}

