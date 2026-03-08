// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/UpgradeItemWidget.h"

#include "Component/ShopComponent.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Core/LFGameInstance.h"
#include "Data/UpgradeItem.h"

void UUpgradeItemWidget::Setup(UUpgradeItem* ItemInstance, UShopComponent* InShopComponent,
                               APlayerController* InPlayerController)
{
	UpgradeItemInstance = ItemInstance;
	OwningShopComponent = InShopComponent;
	OwningPlayerController = InPlayerController;


	if (UpgradeItemInstance)
	{
		//获取信息并填充UI
		ItemNameText->SetText(ItemInstance->GetItemName());
		ItemDescriptionText->SetText(ItemInstance->GetItemDescription());
		ItemPriceText->SetText(FText::AsNumber(ItemInstance->GetItemPrice()));
		ItemTypeText->SetText(ItemInstance->GetUpgradeTypeText());
		ItemValueText->SetText(FText::AsNumber(ItemInstance->GetUpgradeValue()));
	}
	// 检查玩家货币是否足够，并更新按钮状态
	if (OwningPlayerController)
	{
		ULFGameInstance* GameInstance = OwningPlayerController->GetGameInstance<ULFGameInstance>();
		if (GameInstance && OwningShopComponent)
		{
			const bool bCanAfford = GameInstance->GetInGameCurrency() >= ItemInstance->GetItemPrice();
			PurchaseButton->SetIsEnabled(bCanAfford);
		}
	}
}

void UUpgradeItemWidget::NativeConstruct()
{
	Super::NativeConstruct();
	// 绑定按钮点击事件
	if (PurchaseButton)
	{
		PurchaseButton->OnClicked.AddDynamic(this, &UUpgradeItemWidget::OnPurchaseButtonClicked);
	}
}

void UUpgradeItemWidget::OnPurchaseButtonClicked()
{
	if (OwningShopComponent && UpgradeItemInstance && OwningPlayerController)
	{
		OwningShopComponent->PurchaseUpgrade(OwningPlayerController, UpgradeItemInstance);
	}
}
