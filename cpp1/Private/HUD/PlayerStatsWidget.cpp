// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/PlayerStatsWidget.h"

#include "HUD/LFHUD.h"

void UPlayerStatsWidget::ReturnToGame()
{
	// 获取PlayerController，再通过它获取HUD
	if (APlayerController* PlayerController = GetOwningPlayer())
	{
		if (ALFHUD* HUD = PlayerController->GetHUD<ALFHUD>())
		{
			// 调用HUD的Toggle函数来关闭属性界面
			HUD->TogglePlayerStatsScreen();
		}
	}
}
