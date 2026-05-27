// Fill out your copyright notice in the Description page of Project Settings.


#include "FrameComponent.h"

#include "BlasterCharacter.h"
#include "Components/BoxComponent.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"

// Sets default values for this component's properties
UFrameComponent::UFrameComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UFrameComponent::SaveFramePackage(FFramePackage& Frame)
{
	if (Character)
	{
		UE_LOG(LogTemp,Warning,TEXT("Saving Frame Package"));
		Frame.Time = GetWorld()->GetTimeSeconds();
		for (auto& pair : Character->HitBoxes)
		{
			FBoxInfo Info;
			Info.Location = pair.Value->GetComponentLocation();
			Info.Rotation = pair.Value->GetComponentRotation();
			Info.BoxExtend = pair.Value->GetScaledBoxExtent();
			Frame.HitBoxesInfo.Add(pair.Key,Info);
		}
	}
}

void UFrameComponent::ShowFramePackage(const FFramePackage& Frame, FColor Color)
{
	UE_LOG(LogTemp, Warning, TEXT("Show Frame Package"));
	for (auto& pair : Frame.HitBoxesInfo)
	{
		DrawDebugBox(
			GetWorld(),
			pair.Value.Location,
			pair.Value.BoxExtend,
			FQuat(pair.Value.Rotation),
			Color,
			true,
			MaxRecordTime,
			0,
			1
		);
	}
}


// Called when the game starts
void UFrameComponent::BeginPlay()
{
	Super::BeginPlay();
}


// Called every frame
void UFrameComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (Frames.Num() <= 1)
	{
		FFramePackage ThisFrame;
		SaveFramePackage(ThisFrame);
		Frames.AddHead(ThisFrame);
	}
	else
	{
		float HistoryLength = Frames.GetHead()->GetValue().Time - Frames.GetTail()->GetValue().Time;
		while (HistoryLength > MaxRecordTime)
		{
			Frames.RemoveNode(Frames.GetTail());
			HistoryLength = Frames.GetHead()->GetValue().Time - Frames.GetTail()->GetValue().Time;
		}
		FFramePackage ThisFrame;
		SaveFramePackage(ThisFrame);
		Frames.AddHead(ThisFrame);
		ShowFramePackage(ThisFrame,FColor::Orange);
	}
}

void UFrameComponent::SetCharacter(ABlasterCharacter* character)
{
	if (!character)
	{
		UE_LOG(LogTemp,Warning,TEXT("[FrameComponent]character NULL"));
	}
	Character = character;
}

