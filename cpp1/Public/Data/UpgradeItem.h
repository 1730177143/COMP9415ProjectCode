// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "UpgradeItem.generated.h"

/**
 * @enum EUpgradeType
 * @brief 定义了升级项目可以影响的属性类型
 */
UENUM(BlueprintType)
enum class EUpgradeType : uint8
{
	Health UMETA(DisplayName = "Health"),
	Armor UMETA(DisplayName = "Armor"),
	MovementSpeed UMETA(DisplayName = "MovementSpeed"),
	Damage UMETA(DisplayName = "Damage")
};

/**
 * @class UUpgradeItem
 * @brief 代表一个可购买的升级项目的数据对象
 */
UCLASS(Blueprintable,Abstract)
class CPP1_API UUpgradeItem : public UObject
{
	GENERATED_BODY()

public:
	UUpgradeItem();

	// 获取物品名称
	UFUNCTION(BlueprintPure, Category = "UpgradeProperty")
	FORCEINLINE FText GetItemName() const { return ItemName; }

	// 获取物品描述
	UFUNCTION(BlueprintPure, Category = "UpgradeProperty")
	FORCEINLINE FText GetItemDescription() const { return ItemDescription; }

	// 获取物品价格
	UFUNCTION(BlueprintPure, Category = "UpgradeProperty")
	FORCEINLINE int32 GetItemPrice() const { return ItemPrice; }

	// 获取升级类型
	UFUNCTION(BlueprintPure, Category = "UpgradeProperty")
	FORCEINLINE EUpgradeType GetUpgradeType() const { return UpgradeType; }

	// 获取升级数值
	UFUNCTION(BlueprintPure, Category = "UpgradeProperty")
	FORCEINLINE float GetUpgradeValue() const { return UpgradeValue; }

	UFUNCTION(BlueprintCallable, Category = "UpgradeProperty")
	FText GetUpgradeTypeText() const;
protected:
	// 物品名称
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UpgradeProperty")
	FText ItemName;

	// 物品描述
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UpgradeProperty")
	FText ItemDescription;

	// 价格
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UpgradeProperty")
	int32 ItemPrice;

	// 升级类型
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UpgradeProperty")
	EUpgradeType UpgradeType;

	// 升级效果的数值（例如，增加10点生命值，或增加0.1的速度乘数）
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UpgradeProperty")
	float UpgradeValue;
};
