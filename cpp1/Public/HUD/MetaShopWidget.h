// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/MetaUpgradeType.h"
#include "MetaShopWidget.generated.h"

// 定义一个结构体，传递单个升级项的完整UI信息到蓝图
USTRUCT(BlueprintType)
struct FMetaUpgradeUIInfo
{
	GENERATED_BODY()

	// 升级类型，用于在点击购买时传回C++
	UPROPERTY(BlueprintReadOnly, Category = "UI Info")
	EMetaUpgradeType MetaUpgradeType;

	// UI显示信息
	UPROPERTY(BlueprintReadOnly, Category = "UI Info")
	FText MetaItemName;

	UPROPERTY(BlueprintReadOnly, Category = "UI Info")
	FText MetaItemDescription;

	UPROPERTY(BlueprintReadOnly, Category = "UI Info")
	TObjectPtr<UTexture2D> MetaItemIcon;

	// 动态信息
	UPROPERTY(BlueprintReadOnly, Category = "UI Info")
	int32 MetaCurrentLevel = 0;

	UPROPERTY(BlueprintReadOnly, Category = "UI Info")
	int32 MetaMaxLevel = 10;

	UPROPERTY(BlueprintReadOnly, Category = "UI Info")
	int32 MetaCostForNextLevel = -1; // -1 表示已满级或无法购买

	UPROPERTY(BlueprintReadOnly, Category = "UI Info")
	bool bMetaCanAfford = false;
};

class ULFGameInstance;
class UMetaShopManager;
class UTextBlock;
class UWrapBox;
/**
 * @class UMetaShopWidget
 * @brief 局外商店UI的C++基类，处理所有逻辑。
 */
UCLASS()
class CPP1_API UMetaShopWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	// 供蓝图按钮调用的“返回主菜单”函数
	UFUNCTION(BlueprintCallable, Category = "Meta Shop")
	void ReturnToMainMenu();

	// 刷新整个商店的显示
	UFUNCTION(BlueprintCallable, Category = "Meta Shop")
	void RefreshShopDisplay();

	// 响应来自MetaShopManager的购买结果
	UFUNCTION()
	void OnPurchaseCompleted(bool bSuccess, const FText& Message);

	// 响应来自GameInstance的货币数量变化
	UFUNCTION()
	void OnMetaCurrencyChanged(int32 NewCurrency);

	// 所有升级项的信息
	UFUNCTION(BlueprintImplementableEvent, Category = "Meta Shop")
	void OnRefreshUI(const TArray<FMetaUpgradeUIInfo>& AllUpgradesInfo);

	// 显示通知（如“购买成功”、“货币不足”）。
	UFUNCTION(BlueprintImplementableEvent, Category = "Meta Shop")
	void ShowNotification(const FText& Message, bool bIsSuccess);


	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PlayerMetaCurrencyText;

public:
	// 暴露给蓝图的购买函数。蓝图中的购买按钮将调用此函数。
	UFUNCTION(BlueprintCallable, Category = "Meta Shop")
	void PurchaseUpgrade(EMetaUpgradeType UpgradeType);

private:
	UPROPERTY()
	TObjectPtr<ULFGameInstance> GameInstance;

	UPROPERTY()
	TObjectPtr<UMetaShopManager> ShopManager;
};
