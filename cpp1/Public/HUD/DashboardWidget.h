// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "DashboardWidget.generated.h"


class UCanvasPanel;
class UFloatingTextWidget;
/**
 * 
 */
UCLASS()
class CPP1_API UDashboardWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> HealthBar;
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UProgressBar> ArmorBar;

	// 货币、通关数、杀敌数的Text控件（需在蓝图中绑定同名控件）
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> Text_MetaCurrency; // 局外货币（如：“局外货币：100”）
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> Text_InGameCurrency; // 局内货币（如：“局内货币：50”）
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> Text_PassedLevels; // 通关数（如：“通关：2/15”）
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> Text_KilledEnemies; // 杀敌数（如：“杀敌：30”）
	// 用于承载浮动文字的画布
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCanvasPanel> FloatingTextCanvas;

	void UpdateHealthBar(float HealthPercent) const;
	void UpdateArmorBar(float ArmorPercent) const;

	// 4个状态的更新函数（接收数据并刷新Text）
	UFUNCTION(BlueprintCallable, Category = "UI Update")
	void UpdateMetaCurrency(int32 MetaCurrency) const;
	UFUNCTION(BlueprintCallable, Category = "UI Update")
	void UpdateInGameCurrency(int32 InGameCurrency) const;
	UFUNCTION(BlueprintCallable, Category = "UI Update")
	void UpdatePassedLevels(int32 PassedLevels, int32 TotalLevels) const;
	UFUNCTION(BlueprintCallable, Category = "UI Update")
	void UpdateKilledEnemies(int32 KilledEnemies) const;
};
