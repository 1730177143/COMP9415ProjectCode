// Fill out your copyright notice in the Description page of Project Settings.


#include "Data/UpgradeItem.h"

UUpgradeItem::UUpgradeItem()
{
	ItemName = FText::FromString("DefaultName");
	ItemDescription = FText::FromString("DefaultDescription");
	ItemPrice = 5;
	UpgradeType = EUpgradeType::Health;
	UpgradeValue = 10.f;
}

FText UUpgradeItem::GetUpgradeTypeText() const
{
	const UEnum* EnumPtr = StaticEnum<EUpgradeType>();
	if (!EnumPtr)
	{
		return FText::FromString("Unknown");
	}
	return EnumPtr->GetDisplayNameTextByValue(static_cast<int64>(UpgradeType));
}
