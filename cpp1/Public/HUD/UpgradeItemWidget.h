// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "UpgradeItemWidget.generated.h"

class ALumenfallPlayerController;
class UShopComponent;
class UUpgradeItem;
class UButton;
class UTextBlock;
/**
 * 
 */
UCLASS()
class CPP1_API UUpgradeItemWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// 设置此控件显示哪个升级项
	void Setup(UUpgradeItem* ItemInstance, UShopComponent* InShopComponent, APlayerController* InPlayerController);

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ItemNameText;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ItemDescriptionText;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ItemPriceText;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ItemTypeText;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> ItemValueText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> PurchaseButton;

private:
	UFUNCTION()
	void OnPurchaseButtonClicked();

	UPROPERTY()
	TObjectPtr<UUpgradeItem> UpgradeItemInstance;

	// 商店组件的引用，用于发起购买请求
	UPROPERTY()
	TObjectPtr<UShopComponent> OwningShopComponent;
	// 玩家控制器引用
	UPROPERTY()
	TObjectPtr<APlayerController> OwningPlayerController;
};
