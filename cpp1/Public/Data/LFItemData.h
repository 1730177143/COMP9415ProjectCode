#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "LFItemData.generated.h"

class ULFItemDefinition;

UENUM()
enum class ELFItemType : uint8
{
	Weapon UMETA(DisplayName="Weapon"),
	Consumable UMETA(DisplayName="Consumable"),
	Currency UMETA(DisplayName="Currency"),
	MetaCurrency UMETA(DisplayName="MetaCurrency"),
};

USTRUCT()
struct FLFItemText
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere)
	FText Name;
	UPROPERTY(EditAnywhere)
	FText Description;
};

USTRUCT()
struct FLFItemData : public FTableRowBase
{
	GENERATED_BODY()
	UPROPERTY(EditAnywhere, Category="LFItemData")
	FName ID;
	UPROPERTY(EditAnywhere, Category="LFItemData")
	ELFItemType ItemType;
	UPROPERTY(EditAnywhere, Category="LFItemData")
	FLFItemText ItemText;
	UPROPERTY(EditAnywhere, Category="LFItemData")
	TObjectPtr<ULFItemDefinition> ItemBase;
};
