// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "SwitchWeaponEntryWidget.generated.h"

/**
 * 
 */
UCLASS()
class BLASTER_API USwitchWeaponEntryWidget : public UUserWidget
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere,Category="Attributes")
	FName WidgetID;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* NameTextBlock;

protected:

	virtual void NativeConstruct() override;

public:

	FName GetWidgetID() const;

	void SetID(FName ID);

};
