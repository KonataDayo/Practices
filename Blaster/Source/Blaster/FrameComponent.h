// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FrameComponent.generated.h"

class ABlasterCharacter;

USTRUCT(BlueprintType)
struct FBoxInfo
{
	GENERATED_BODY()

	UPROPERTY()
	FVector Location;

	UPROPERTY()
	FRotator Rotation;

	UPROPERTY()
	FVector BoxExtend;
};

USTRUCT(BlueprintType)
struct FFramePackage
{
	GENERATED_BODY()

	UPROPERTY()
	float Time;

	UPROPERTY()
	TMap<FName,FBoxInfo> HitBoxesInfo;
};

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class BLASTER_API UFrameComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UFrameComponent();

	void SaveFramePackage(FFramePackage& Frame);

	void ShowFramePackage(const FFramePackage& Frame,FColor Color);
protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	UPROPERTY()
	ABlasterCharacter* Character;

	UPROPERTY(EditAnywhere)
	float MaxRecordTime;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	TDoubleLinkedList<FFramePackage> Frames;

	void SetCharacter(ABlasterCharacter* character);

};
