// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/MetaShopWidget.h"
#include "Components/TextBlock.h"
#include "Core/LFGameInstance.h"
#include "Core/MetaShopManager.h"
#include "Data/MetaUpgradeItem.h"
#include "HUD/LFHUD.h"

void UMetaShopWidget::NativeConstruct()
{
	Super::NativeConstruct();
	//  获取核心对象的引用
	GameInstance = GetGameInstance<ULFGameInstance>();
	if (GameInstance)
	{
		ShopManager = GameInstance->MetaShopManager;

		//  绑定委托，当核心数据变化时，自动调用我们的处理函数
		GameInstance->OnMetaCurrencyChanged.AddDynamic(this, &UMetaShopWidget::OnMetaCurrencyChanged);
		if (ShopManager)
		{
			ShopManager->OnMetaPurchaseResult.AddDynamic(this, &UMetaShopWidget::OnPurchaseCompleted);
		}
	}

	//  首次打开时，立即刷新一次UI显示
	RefreshShopDisplay();

	// 首次打开时，也刷新一次货币显示
	if (GameInstance)
	{
		OnMetaCurrencyChanged(GameInstance->MetaCurrency);
	}
}

void UMetaShopWidget::NativeDestruct()
{
	// 在控件销毁时，解除所有委托绑定，防止悬空指针和崩溃
	if (GameInstance)
	{
		GameInstance->OnMetaCurrencyChanged.RemoveDynamic(this, &UMetaShopWidget::OnMetaCurrencyChanged);
		if (ShopManager)
		{
			ShopManager->OnMetaPurchaseResult.RemoveDynamic(this, &UMetaShopWidget::OnPurchaseCompleted);
		}
	}
	Super::NativeDestruct();
}

void UMetaShopWidget::ReturnToMainMenu()
{
	if (APlayerController* PlayerController = GetOwningPlayer())
	{
		if (ALFHUD* HUD = PlayerController->GetHUD<ALFHUD>())
		{
			// 调用HUD的函数来关闭局外商店
			HUD->CloseMetaShopUI();
		}
	}
}

void UMetaShopWidget::RefreshShopDisplay()
{
	if (!ShopManager || !GameInstance) { return; }


	//  准备一个数组，用于存放所有升级项的UI信息
	TArray<FMetaUpgradeUIInfo> AllUpgradesInfo;

	//  遍历所有可用的升级类型
	for (const auto& Pair : ShopManager->GetAvailableMetaUpgrades()) // 假设ShopManager提供GetAvailableUpgrades()
	{
		EMetaUpgradeType Type = Pair.Key;
		UMetaUpgradeItem* ItemData = Pair.Value;

		if (!ItemData) continue;

		//  为每个升级项填充UI信息结构体
		FMetaUpgradeUIInfo Info;
		Info.MetaUpgradeType = Type;
		Info.MetaItemName = ItemData->MetaItemName;
		Info.MetaItemDescription = ItemData->MetaItemDescription;
		Info.MetaItemIcon = ItemData->MetaItemIcon;
		Info.MetaCurrentLevel = ShopManager->GetMetaUpgradeLevel(Type);
		Info.MetaMaxLevel = ItemData->MetaMaxLevel;
		Info.MetaCostForNextLevel = ShopManager->GetMetaCostForNextLevel(Type);
		Info.bMetaCanAfford = (Info.MetaCostForNextLevel != -1) && (GameInstance->MetaCurrency >= Info.MetaCostForNextLevel);

		AllUpgradesInfo.Add(Info);
	}

	//  调用蓝图实现的事件，将准备好的数据数组传递给蓝图
	OnRefreshUI(AllUpgradesInfo);
}

void UMetaShopWidget::OnPurchaseCompleted(bool bSuccess, const FText& Message)
{
	//  调用蓝图事件，显示通知
	ShowNotification(Message, bSuccess);

	//  如果购买成功，则刷新整个商店的显示（更新等级、花费等）
	if (bSuccess)
	{
		RefreshShopDisplay();
	}
}

void UMetaShopWidget::OnMetaCurrencyChanged(int32 NewCurrency)
{
	// 直接在C++中更新货币文本控件的内容
	if (PlayerMetaCurrencyText)
	{
		PlayerMetaCurrencyText->SetText(FText::AsNumber(NewCurrency));
	}
}

void UMetaShopWidget::PurchaseUpgrade(EMetaUpgradeType UpgradeType)
{
	// 将UI的购买请求直接转发给ShopManager处理
	if (ShopManager)
	{
		ShopManager->PurchaseMetaUpgrade(UpgradeType);
	}
}
