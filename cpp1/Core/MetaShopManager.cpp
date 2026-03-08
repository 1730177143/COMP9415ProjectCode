// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/MetaShopManager.h"
#include "Core/LFGameInstance.h"
#include "Data/MetaUpgradeItem.h"

void UMetaShopManager::InitializeMetaShop(ULFGameInstance* InGameInstance)
{
	OwningGameInstance = InGameInstance;
}

void UMetaShopManager::PurchaseMetaUpgrade(EMetaUpgradeType UpgradeType)
{
	// 安全检查：确保GameInstance有效
	if (!OwningGameInstance)
	{
		OnMetaPurchaseResult.Broadcast(false, FText::FromString("Internal error: GameInstance is invalid"));
		return;
	}
	// 安全检查：从Map中查找对应的升级项定义
	// 1. 用正确的类型接收 Find 的返回值：指向 TObjectPtr 的指针
	UMetaUpgradeItem* const* MetaUpgradeItemPtr = AvailableMetaUpgrades.Find(UpgradeType);
	// 2. 安全检查：先检查指针本身是否有效（是否找到元素），再检查 TObjectPtr 指向的对象是否有效
	if (!MetaUpgradeItemPtr || !*MetaUpgradeItemPtr)
	{
		OnMetaPurchaseResult.Broadcast(false, FText::FromString("Internal error: Upgrade item definition not found"));
		return;
	}
	// 3. 通过 TObjectPtr::Get() 获取原始对象指针
	const UMetaUpgradeItem* UpgradeItem = *MetaUpgradeItemPtr;

	// 检查是否已达最高等级
	const int32 CurrentLevel = GetMetaUpgradeLevel(UpgradeType);
	if (CurrentLevel >= UpgradeItem->MetaMaxLevel)
	{
		OnMetaPurchaseResult.Broadcast(false, FText::FromString("Has reached the highest level"));
		return;
	}

	// 计算升下一级所需的花费
	const int32 Cost = UpgradeItem->GetMetaCostForLevel(CurrentLevel + 1);
	// 检查货币是否足够
	if (OwningGameInstance->MetaCurrency < Cost)
	{
		OnMetaPurchaseResult.Broadcast(false, FText::FromString("Insufficient Metacurrency"));
		return;
	}

	// --- 执行购买 ---
	// 1. 扣除货币
	OwningGameInstance->MetaCurrency -= Cost;

	// 2. 应用升级效果到GameInstance的永久属性上
	FPlayerPermanentStats& Stats = OwningGameInstance->PlayerPermanentStats;
	switch (UpgradeType)
	{
	case EMetaUpgradeType::BonusMaxHealth: Stats.BonusMaxHealth += UpgradeItem->MetaValuePerLevel;
		break;
	case EMetaUpgradeType::BonusMaxArmor: Stats.BonusMaxArmor += UpgradeItem->MetaValuePerLevel;
		break;
	case EMetaUpgradeType::BonusMovementSpeed: Stats.BonusMovementSpeedMultiplier += UpgradeItem->MetaValuePerLevel;
		break;
	case EMetaUpgradeType::BonusDamage: Stats.BonusDamageMultiplier += UpgradeItem->MetaValuePerLevel;
		break;
	default:
		break;
	}
	// 3. 保存游戏数据到磁盘
	OwningGameInstance->SaveGameData();

	// 4. 广播成功委托
	OnMetaPurchaseResult.Broadcast(true, FText::FromString("Level UP !"));
}

int32 UMetaShopManager::GetMetaUpgradeLevel(EMetaUpgradeType UpgradeType) const
{
	// 安全检查
	if (!OwningGameInstance) return 0;

	UMetaUpgradeItem* const* MetaUpgradeItemPtr = AvailableMetaUpgrades.Find(UpgradeType);

	if (!MetaUpgradeItemPtr || !*MetaUpgradeItemPtr || (*MetaUpgradeItemPtr)->MetaValuePerLevel <= 0)
	{
		return 0;
	}
	const UMetaUpgradeItem* UpgradeItem = *MetaUpgradeItemPtr;

	// 从GameInstance获取当前的永久属性
	const FPlayerPermanentStats& Stats = OwningGameInstance->PlayerPermanentStats;
	float CurrentValue = 0.f;

	// 根据类型获取对应的属性总值
	switch (UpgradeType)
	{
	case EMetaUpgradeType::BonusMaxHealth: CurrentValue = Stats.BonusMaxHealth;
		break;
	case EMetaUpgradeType::BonusMaxArmor: CurrentValue = Stats.BonusMaxArmor;
		break;
	case EMetaUpgradeType::BonusMovementSpeed: CurrentValue = Stats.BonusMovementSpeedMultiplier;
		break;
	case EMetaUpgradeType::BonusDamage: CurrentValue = Stats.BonusDamageMultiplier;
		break;
	default: break;
	}

	// 通过当前属性总值和每一级的提升量，反推出当前等级
	return FMath::RoundToInt(CurrentValue / UpgradeItem->MetaValuePerLevel);
}

int32 UMetaShopManager::GetMetaCostForNextLevel(EMetaUpgradeType UpgradeType) const
{
	UMetaUpgradeItem* const* MetaUpgradeItemPtr = AvailableMetaUpgrades.Find(UpgradeType);
	if (!MetaUpgradeItemPtr || !*MetaUpgradeItemPtr)
	{
		return -1;
	} // -1 表示错误或无法购买

	// 获取当前等级，并计算升到下一级（CurrentLevel + 1）的费用
	const int32 CurrentLevel = GetMetaUpgradeLevel(UpgradeType);
	return (*MetaUpgradeItemPtr)->GetMetaCostForLevel(CurrentLevel + 1);
}
