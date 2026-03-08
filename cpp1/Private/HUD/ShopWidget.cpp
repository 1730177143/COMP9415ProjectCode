// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/ShopWidget.h"

#include "Component/ShopComponent.h"
#include "Components/TextBlock.h"
#include "Components/WrapBox.h"
#include "Core/LFGameInstance.h"
#include "HUD/LFHUD.h"
#include "HUD/UpgradeItemWidget.h"
#include "Level/MerchantActor.h"

void UShopWidget::InitializeWidget(AMerchantActor* InMerchantActor)
{
	MerchantActor = InMerchantActor;
	if (MerchantActor)
	{
		ShopComponent = MerchantActor->FindComponentByClass<UShopComponent>();
	}
	RefreshUpgrades();
}

void UShopWidget::NativeConstruct()
{
	Super::NativeConstruct();
	// 绑定GameInstance的货币变化委托
	ULFGameInstance* GameInstance = GetGameInstance<ULFGameInstance>();
	if (GameInstance)
	{
		GameInstance->OnInGameCurrencyChanged.AddDynamic(this, &UShopWidget::OnCurrencyChanged);
		OnCurrencyChanged(GameInstance->GetInGameCurrency());
	}
}

void UShopWidget::NativeDestruct()
{
	// 销毁时解除委托绑定
	ULFGameInstance* GameInstance = GetGameInstance<ULFGameInstance>();
	if (GameInstance)
	{
		GameInstance->OnInGameCurrencyChanged.RemoveDynamic(this, &UShopWidget::OnCurrencyChanged);
	}
	Super::NativeDestruct();
}

void UShopWidget::RefreshUpgrades()
{
	if (!ShopComponent || !UpgradeItemWidgetClass || !UpgradesContainer)
	{
		return;
	}
	// 清空现有的商品列表
	UpgradesContainer->ClearChildren();

	// 获取可用的升级项
	const TArray<UUpgradeItem*>& AvailableUpgrades = ShopComponent->GetAvailableUpgrades();
	APlayerController* PlayerController = GetOwningPlayer();
	if (!PlayerController)
	{
		return;
	}

	for (const auto& Upgrade : AvailableUpgrades)
	{
		UUpgradeItemWidget* ItemWidget = CreateWidget<UUpgradeItemWidget>(this, UpgradeItemWidgetClass);
		if (ItemWidget)
		{
			ItemWidget->Setup(Upgrade, ShopComponent, PlayerController);
			UpgradesContainer->AddChildToWrapBox(ItemWidget);
		}
	}
}

void UShopWidget::ReturnToGame()
{if (APlayerController* PlayerController = GetOwningPlayer())
{
	if (ALFHUD* HUD = PlayerController->GetHUD<ALFHUD>())
	{
		// 调用HUD的ShowShopWidget并传入nullptr来触发其关闭逻辑
		HUD->ShowShopWidget(nullptr);
	}
}
}

void UShopWidget::OnCurrencyChanged(int32 NewCurrency)
{
	if (PlayerCurrencyText)
	{
		// 更新显示的货币数量
		PlayerCurrencyText->SetText(FText::AsNumber(NewCurrency));
	}
	// 货币变化后，刷新整个商品列表以更新按钮的可点击状态
	RefreshUpgrades();
}
