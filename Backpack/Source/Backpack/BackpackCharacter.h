// Copyright 1998-2019 Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"

#include "Engine/DataTable.h"

#include "BackpackCharacter.generated.h"

//store items that can be crafted
USTRUCT(BlueprintType)
struct FCraftingInfo : public FTableRowBase
{
	GENERATED_BODY()
public:
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName ComponentID;//使用物件的id，比如劈柴行为 这个FName存的是Axe
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName ProductID;//这个存的就是产品，木头 product actually get created
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool bDestroyItemA;//use to destroy AXE(Component)

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool bDestroyItemB;
};


USTRUCT(BlueprintType)//allow blueprint to use this struct
struct FInventoryItem : public FTableRowBase
{
	GENERATED_BODY()
public:

	FInventoryItem()
	{
		Name = FText::FromString("Item");
		Action = FText::FromString("Use");
		Description = FText::FromString("Please Enter a Description For the Item");
		Value = 10;
	}
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FName ItemID;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TSubclassOf<class APickup> ItemPickup;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FText Name;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FText Action;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	int32 Value;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	UTexture2D* Thumbnail;
	
	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	FText Description;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	bool bCanBeUsed;

	UPROPERTY(EditAnywhere,BlueprintReadWrite)
	TArray<FCraftingInfo>CraftCombination;

	bool operator==(const FInventoryItem& Item) const
	{
		if (ItemID == Item.ItemID)
		{
			return true;
		}
		else return false;
	}
};

UCLASS(config=Game)
class ABackpackCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Camera boom positioning the camera behind the character */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	/** Follow camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;
public:
	ABackpackCharacter();

	/** Base turn rate, in deg/sec. Other scaling may affect final turn rate. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Camera)
	float BaseTurnRate;

	/** Base look up/down rate, in deg/sec. Other scaling may affect final rate. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Camera)
	float BaseLookUpRate;

protected:
	//My functions
	void CheckForInterables();
	
	UFUNCTION(BlueprintCallable,Category = "Utilities")
	FVector GetRandomLocationAround(float Radius = 500.0f);


	/** Resets HMD orientation in VR. */
	void OnResetVR();

	/** Called for forwards/backward input */
	void MoveForward(float Value);

	/** Called for side to side input */
	void MoveRight(float Value);

	/** 
	 * Called via input to turn at a given rate. 
	 * @param Rate	This is a normalized rate, i.e. 1.0 means 100% of desired turn rate
	 */
	void TurnAtRate(float Rate);

	/**
	 * Called via input to turn look up/down at a given rate. 
	 * @param Rate	This is a normalized rate, i.e. 1.0 means 100% of desired turn rate
	 */
	void LookUpAtRate(float Rate);

	/** Handler for when a touch input begins. */
	void TouchStarted(ETouchIndex::Type FingerIndex, FVector Location);

	/** Handler for when a touch input stops. */
	void TouchStopped(ETouchIndex::Type FingerIndex, FVector Location);

	virtual void Tick(float DeltaTime) override;



protected:
	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	// End of APawn interface

public:
	/** Returns CameraBoom subobject **/
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	/** Returns FollowCamera subobject **/
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};

