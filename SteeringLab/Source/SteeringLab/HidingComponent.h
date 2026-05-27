// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "HidingComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class STEERINGLAB_API UHidingComponent : public UActorComponent
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<AActor*> Obstacles;

	UPROPERTY(EditAnywhere, Category = "FindCover")
	float SearchRange = 1000.f;

	UPROPERTY(EditAnywhere, Category = "FindCover")
	float DistFromObstacle = 0.f;
public:	
	UHidingComponent();

	void GetNearbyObstacles();

	TArray<AActor*> GetObstacleArray();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	float GetDistFromObstacle() const;
};
