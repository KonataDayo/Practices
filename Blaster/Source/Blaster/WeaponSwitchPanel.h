// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SwitchWeaponEntryWidget.h"
#include "Blueprint/UserWidget.h"
#include "WeaponSwitchPanel.generated.h"

class UScrollBox;
class AWeapon;
/**
 * 
 */
UCLASS()
class BLASTER_API UWeaponSwitchPanel : public UUserWidget
{
	GENERATED_BODY()

	UPROPERTY(meta = (BindWidget))
	UScrollBox* WeaponScrollBox;

public:

	void AddChildToWidget(USwitchWeaponEntryWidget* widget);

};

