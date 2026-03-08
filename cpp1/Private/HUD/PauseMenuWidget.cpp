// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/PauseMenuWidget.h"

#include "Core/LumenfallPlayerController.h"
#include "HUD/LFHUD.h"

void UPauseMenuWidget::ContinueGame()
{
	// 获取拥有此UI的PlayerController
	if (ALumenfallPlayerController* PlayerController = GetOwningPlayer<ALumenfallPlayerController>())
	{
		if (ALFHUD* HUD = Cast<ALFHUD>(PlayerController->GetHUD()))
		{
			// 调用HUD中的函数来处理逻辑
			HUD->HandleContinueGame();
		}
	}
}

void UPauseMenuWidget::RestartLevel()
{
	if (ALumenfallPlayerController* PlayerController = GetOwningPlayer<ALumenfallPlayerController>())
	{
		if (ALFHUD* HUD = Cast<ALFHUD>(PlayerController->GetHUD()))
		{
			HUD->HandleRestartLevel();
		}
	}
}

void UPauseMenuWidget::BackToMainMenu()
{
	if (ALumenfallPlayerController* PlayerController = GetOwningPlayer<ALumenfallPlayerController>())
	{
		if (ALFHUD* HUD = Cast<ALFHUD>(PlayerController->GetHUD()))
		{
			HUD->HandleBackToMainMenu();
		}
	}
}
