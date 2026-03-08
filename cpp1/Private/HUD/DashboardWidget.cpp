// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/DashboardWidget.h"

#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "HUD/FloatingTextWidget.h"

void UDashboardWidget::UpdateHealthBar(float HealthPercent) const
{
	UE_LOG(LogTemp, Warning, TEXT("The widget receives a health value:%f"), HealthPercent);
	HealthBar->SetPercent(HealthPercent);
}

void UDashboardWidget::UpdateArmorBar(float ArmorPercent) const
{
	UE_LOG(LogTemp, Warning, TEXT("Widget receives armor values:%f"), ArmorPercent);
	ArmorBar->SetPercent(ArmorPercent);
}

void UDashboardWidget::UpdateMetaCurrency(int32 MetaCurrency) const
{
	if (Text_MetaCurrency)
	{
		FString Text = FString::Printf(TEXT("MetaCurrency:%d"), MetaCurrency);
		Text_MetaCurrency->SetText(FText::FromString(Text));
	}
}

void UDashboardWidget::UpdateInGameCurrency(int32 InGameCurrency) const
{
	if (Text_InGameCurrency)
	{
		FString Text = FString::Printf(TEXT("Currency:%d"), InGameCurrency);
		Text_InGameCurrency->SetText(FText::FromString(Text));
	}
}

void UDashboardWidget::UpdatePassedLevels(int32 PassedLevels, int32 TotalLevels) const
{
	if (Text_PassedLevels)
	{
		FString Text = FString::Printf(TEXT("PassedLevels:%d/%d"), PassedLevels, TotalLevels);
		Text_PassedLevels->SetText(FText::FromString(Text));
	}
}

void UDashboardWidget::UpdateKilledEnemies(int32 KilledEnemies) const
{
	if (Text_KilledEnemies)
	{
		FString Text = FString::Printf(TEXT("KilledEnemies:%d"), KilledEnemies);
		Text_KilledEnemies->SetText(FText::FromString(Text));
	}
}


