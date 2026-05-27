// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponSwitchPanel.h"
#include "Weapon.h"
#include "Components/ScrollBox.h"
#include "SwitchWeaponEntryWidget.h"



void UWeaponSwitchPanel::AddChildToWidget(USwitchWeaponEntryWidget* widget)
{
	if (widget == nullptr || WeaponScrollBox == nullptr) return;
	WeaponScrollBox->AddChild(widget);
}
