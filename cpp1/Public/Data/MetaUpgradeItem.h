// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MetaUpgradeType.h"
#include "Engine/DataAsset.h"
#include "MetaUpgradeItem.generated.h"

/**
 * @class UMetaUpgradeItem
 * @brief 一个数据资产，用于定义一个永久性升级项的所有属性。
 * 策划可以在编辑器中创建该资产的实例，来配置不同的升级项。
 */
UCLASS(Blueprintable, BlueprintType)
class CPP1_API UMetaUpgradeItem : public UDataAsset
{
	GENERATED_BODY()

public:
	// 此升级项对应的属性类型，用于逻辑判断
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Upgrade")
	EMetaUpgradeType MetaUpgradeType;

	// UI显示信息
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade|UI")
	FText MetaItemName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade|UI", meta = (MultiLine = true))
	FText MetaItemDescription;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade|UI")
	TObjectPtr<UTexture2D> MetaItemIcon;

	// 升级效果：每一级（每次购买）提升多少数值
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade|Effect")
	float MetaValuePerLevel = 10.f;

	// --- 花费计算模型 ---
	// 升到1级所需的基础花费
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade|Cost")
	int32 MetaBaseCost = 50;

	// 每升一级，花费线性增加多少
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade|Cost")
	int32 MetaCostIncreasePerLevel = 25;

	// 此项升级的最高可升多少级
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrade|Cost")
	int32 MetaMaxLevel = 10;

	/**
	 * @brief 根据一个线性模型计算升到指定等级所需的花费
	 * @param TargetLevel 目标等级 (例如，从0级升到1级，TargetLevel为1)
	 * @return 升到该等级所需的花费。如果无法升级（如超过最大等级），返回-1。
	 */
	UFUNCTION(BlueprintPure, Category = "Upgrade|Cost")
	int32 GetMetaCostForLevel(int32 TargetLevel) const
	{
		// 等级无效或超过最大等级时，返回-1表示不可购买
		if (TargetLevel <= 0 || TargetLevel > MetaMaxLevel) return -1;
		// 线性消费模型：Cost = Base + (Level - 1) * Increase
		return MetaBaseCost + (TargetLevel - 1) * MetaCostIncreasePerLevel;
	}
};
