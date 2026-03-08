// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Data/UpgradeItem.h"
#include "ShopComponent.generated.h"
class ALFPlayerCharacter;
// 前向声明，避免不必要的头文件引用
class ULFGameInstance;
class UUpgradeItem;

/**
 * @brief 购买结果的动态多播委托
 * @param bSuccess 是否购买成功
 * @param Message 交易结果信息（如“购买成功”或“货币不足”）
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPurchaseResult, bool, bSuccess, FText, Message);

/**
 * @class UShopComponent
 * @brief 管理商店的库存和购买逻辑
 */

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CPP1_API UShopComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UShopComponent();

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	/*
	* @brief 购买一个升级项目
	* @param UpgradeItem 要购买的物品
	* @return 是否成功触发购买流程（不代表最终成功，结果通过OnPurchaseResult广播）
	*/
	UFUNCTION(Blueprintable, Category="Shop")
	bool PurchaseUpgrade(APlayerController* PurchasingPlayer, UUpgradeItem* UpgradeItem);

	bool ApplyUpgradeToCharacter(ALFPlayerCharacter* PlayerCharacter, UUpgradeItem* UpgradeItem);
	/**
	* @brief 获取商店当前所有可用的升级项目
	* @return 升级项目的数组
	*/
	UFUNCTION(BlueprintCallable, Category="Shop")
	TArray<UUpgradeItem*> GetAvailableUpgrades() const;

	// 蓝图可绑定的购买结果委托
	UPROPERTY(BlueprintAssignable, Category="Shop")
	FOnPurchaseResult OnPurchaseResult;

protected:
	/**
	 * @brief 在蓝图中配置的、此商店可出售的升级项目类型列表
	 * 商店初始化时会根据这个列表生成实际的物品实例
	*/
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Shop")
	TArray<TSubclassOf<UUpgradeItem>> AvailableUpgradeClasses;
	// 商店库存中实际的升级项目实例
	UPROPERTY()
	TArray<UUpgradeItem*> UpgradeItemsArray;
	// 游戏实例的引用，用于获取和修改全局数据（如玩家货币）
	UPROPERTY()
	TObjectPtr<ULFGameInstance> GameInstance;
	// 初始化商店库存
	void InitializeShopInventory();
};
