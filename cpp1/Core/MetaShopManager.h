// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Data/MetaUpgradeType.h"
#include "MetaShopManager.generated.h"

class ULFGameInstance;
class UMetaUpgradeItem;
// 声明一个委托，用于在购买结束后广播结果（成功或失败）和提示信息
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMetaPurchaseResult, bool, bSuccess, const FText&, Message);

/**
 * @class UMetaShopManager
 * @brief 局外商店的逻辑处理中心。这是一个UObject，将被GameInstance持有。
 */
UCLASS(BlueprintType, Blueprintable)
class CPP1_API UMetaShopManager : public UObject
{
	GENERATED_BODY()

public:
	// 初始化函数，由GameInstance在创建后调用，传入自身的引用
	void InitializeMetaShop(ULFGameInstance* InGameInstance);

	// 购买一个升级项的核心函数，暴露给蓝图（UI）调用
	UFUNCTION(BlueprintCallable, Category = "MetaShop")
	void PurchaseMetaUpgrade(EMetaUpgradeType UpgradeType);

	// 获取指定升级项的当前等级，用于UI显示
	UFUNCTION(BlueprintPure, Category = "MetaShop")
	int32 GetMetaUpgradeLevel(EMetaUpgradeType UpgradeType) const;

	// 获取升下一级所需的花费，用于UI显示
	UFUNCTION(BlueprintPure, Category = "MetaShop")
	int32 GetMetaCostForNextLevel(EMetaUpgradeType UpgradeType) const;

	// 购买结果的委托，UI可以绑定这个委托来接收反馈
	UPROPERTY(BlueprintAssignable, Category = "MetaShop")
	FOnMetaPurchaseResult OnMetaPurchaseResult;

	UFUNCTION(BlueprintPure, Category = "MetaShop")
	FORCEINLINE TMap<EMetaUpgradeType, UMetaUpgradeItem*> GetAvailableMetaUpgrades() { return AvailableMetaUpgrades; }

protected:
	// 在编辑器中配置所有可用的永久升级项。Key是枚举，Value是对应的数据资产。
	//禁用缩略图显示
	UPROPERTY(EditDefaultsOnly, Category = "MetaShop", meta=(DisplayThumbnail="false"))
	TMap<EMetaUpgradeType, UMetaUpgradeItem*> AvailableMetaUpgrades;

private:
	// 持有其拥有者GameInstance的引用，以便访问游戏状态
	UPROPERTY()
	TObjectPtr<ULFGameInstance> OwningGameInstance;
};
