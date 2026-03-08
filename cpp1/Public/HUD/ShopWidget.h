// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ShopWidget.generated.h"

class UShopComponent;
class UUpgradeItemWidget;
class UTextBlock;
class UWrapBox;
class AMerchantActor;
/**
 * 
 */
UCLASS()
class CPP1_API UShopWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitializeWidget(AMerchantActor* InMerchantActor);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	void RefreshUpgrades();

	// 供蓝图按钮调用的“返回游戏”函数
	UFUNCTION(BlueprintCallable, Category = "Shop")
	void ReturnToGame();
	
	UFUNCTION()
	void OnCurrencyChanged(int32 NewCurrency);

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWrapBox> UpgradesContainer;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> PlayerCurrencyText;

	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UUpgradeItemWidget> UpgradeItemWidgetClass;

private:
	UPROPERTY()
	TObjectPtr<AMerchantActor> MerchantActor;
	UPROPERTY()
	TObjectPtr<UShopComponent> ShopComponent;
};
