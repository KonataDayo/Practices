// Fill out your copyright notice in the Description page of Project Settings.


#include "SwitchWeaponEntryWidget.h"

void USwitchWeaponEntryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (NameTextBlock)
	{
		UE_LOG(LogTemp,Warning,TEXT("Name Text Data Set"));
		NameTextBlock->SetText(FText::FromName(WidgetID));
	}
	else UE_LOG(LogTemp, Warning, TEXT("Name Text Block is null"));
}

FName USwitchWeaponEntryWidget::GetWidgetID() const
{
	return WidgetID;
}

void USwitchWeaponEntryWidget::SetID(FName ID)
{
	WidgetID = ID;
	if (NameTextBlock)
	{
		UE_LOG(LogTemp, Warning, TEXT("Name Text Data Set"));
		NameTextBlock->SetText(FText::FromName(WidgetID));
	}
}

